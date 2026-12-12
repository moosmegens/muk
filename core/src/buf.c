#include <muk/buf.h>
#include <muk/memory.h>
#include <muk/result.h>

#define MUK_BUF_MIN_GROW 64


static size_t muk_buf_growth_default_proc(void* state, size_t current, size_t needed)
{
    size_t add = current / 2 + MUK_BUF_MIN_GROW;
    size_t grown = current > MUK_SIZE_MAX - add ? MUK_SIZE_MAX : current + add;

    (void)state;
    return grown < needed ? needed : grown;
}

static size_t muk_buf_growth_exact_proc(void* state, size_t current, size_t needed)
{
    (void)state;
    (void)current;
    return needed;
}


muk_buf_growth_policy muk_buf_growth_policy_default(void)
{
    muk_buf_growth_policy p;
    p.proc = muk_buf_growth_default_proc;
    p.state = NULL;
    return p;
}

muk_buf_growth_policy muk_buf_growth_policy_exact(void)
{
    muk_buf_growth_policy p;
    p.proc = muk_buf_growth_exact_proc;
    p.state = NULL;
    return p;
}


static muk_result muk_buf_set_capacity(muk_buf* buf, const muk_allocator* a, size_t alignment, size_t new_capacity)
{
    unsigned char* data;

    if (!muk_alignment_is_valid(alignment))
        return MUK_RESULT_INVALID_ARGUMENT;

    data = (unsigned char*)muk_allocator_reallocate(a, buf->data, buf->capacity, new_capacity, alignment);
    if (!data)
        return MUK_RESULT_ALLOCATION_FAILED;

    buf->data = data;
    buf->capacity = new_capacity;
    return MUK_RESULT_SUCCESS;
}

static muk_result muk_buf_ensure_for_view(
    muk_buf* buf, const muk_allocator* a, size_t alignment, size_t extra, muk_view* view)
{
    size_t offset;
    int inside = 0;
    muk_result r;

    if (extra <= buf->capacity - buf->size)
        return MUK_RESULT_SUCCESS;

    for (offset = 0; offset < buf->capacity; ++offset)
    {
        if (buf->data + offset == view->data)
        {
            inside = 1;
            break;
        }
    }

    r = muk_buf_ensure_unused_capacity(buf, a, alignment, extra);
    if (r != MUK_RESULT_SUCCESS)
        return r;

    if (inside)
        view->data = buf->data + offset;
    return MUK_RESULT_SUCCESS;
}

muk_result muk_buf_new_capacity(muk_buf* buf, const muk_allocator* a, size_t alignment, size_t capacity)
{
    *buf = muk_buf_new();
    return muk_buf_ensure_total_capacity_precise(buf, a, alignment, capacity);
}

muk_result muk_buf_clone(const muk_buf* src, const muk_allocator* a, size_t alignment, muk_buf* out)
{
    muk_result r = muk_buf_new_capacity(out, a, alignment, src->size);
    if (r != MUK_RESULT_SUCCESS)
        return r;

    muk_buf_push_assume_capacity(out, muk_buf_to_view(src));
    return MUK_RESULT_SUCCESS;
}

muk_result muk_buf_to_owned_span(muk_buf* buf, const muk_allocator* a, size_t alignment, muk_span* out)
{
    unsigned char* data = buf->data;

    if (buf->size == 0)
    {
        muk_buf_delete(buf, a, alignment);
        *out = muk_span_new(NULL, 0);
        return MUK_RESULT_SUCCESS;
    }

    if (buf->size != buf->capacity)
    {
        data = (unsigned char*)muk_allocator_reallocate(a, buf->data, buf->capacity, buf->size, alignment);
        if (!data)
            return MUK_RESULT_ALLOCATION_FAILED;
    }

    *out = muk_span_new(data, buf->size);
    *buf = muk_buf_new();
    return MUK_RESULT_SUCCESS;
}

muk_result muk_buf_ensure_total_capacity_with(
    muk_buf* buf, const muk_allocator* a, size_t alignment, size_t needed, const muk_buf_growth_policy* policy)
{
    size_t grown;
    muk_result r;

    if (needed <= buf->capacity)
        return MUK_RESULT_SUCCESS;

    grown = policy ? policy->proc(policy->state, buf->capacity, needed)
                   : muk_buf_growth_default_proc(NULL, buf->capacity, needed);
    if (grown < needed)
        grown = needed;

    r = muk_buf_set_capacity(buf, a, alignment, grown);
    if (r == MUK_RESULT_ALLOCATION_FAILED && grown > needed)
        r = muk_buf_set_capacity(buf, a, alignment, needed);
    return r;
}

muk_result muk_buf_ensure_unused_capacity_with(
    muk_buf* buf, const muk_allocator* a, size_t alignment, size_t additional, const muk_buf_growth_policy* policy)
{
    if (additional > MUK_SIZE_MAX - buf->size)
        return MUK_RESULT_ALLOCATION_FAILED;

    return muk_buf_ensure_total_capacity_with(buf, a, alignment, buf->size + additional, policy);
}

muk_result muk_buf_ensure_total_capacity_precise(
    muk_buf* buf, const muk_allocator* a, size_t alignment, size_t needed)
{
    if (needed <= buf->capacity)
        return MUK_RESULT_SUCCESS;

    return muk_buf_set_capacity(buf, a, alignment, needed);
}

muk_result muk_buf_resize_uninit(muk_buf* buf, const muk_allocator* a, size_t alignment, size_t new_size)
{
    muk_result r = muk_buf_ensure_total_capacity(buf, a, alignment, new_size);
    if (r != MUK_RESULT_SUCCESS)
        return r;

    buf->size = new_size;
    return MUK_RESULT_SUCCESS;
}

muk_result muk_buf_resize(muk_buf* buf, const muk_allocator* a, size_t alignment, size_t new_size)
{
    size_t old_size = buf->size;
    muk_result r = muk_buf_resize_uninit(buf, a, alignment, new_size);

    if (r == MUK_RESULT_SUCCESS && new_size > old_size)
        muk_memory_fill(buf->data + old_size, 0, new_size - old_size);
    return r;
}

muk_result muk_buf_shrink_and_free(muk_buf* buf, const muk_allocator* a, size_t alignment, size_t new_size)
{
    unsigned char* data;

    if (new_size > buf->size)
        return MUK_RESULT_OUT_OF_BOUNDS;

    buf->size = new_size;

    if (new_size == 0)
    {
        muk_buf_delete(buf, a, alignment);
        return MUK_RESULT_SUCCESS;
    }

    if (new_size < buf->capacity)
    {
        data = (unsigned char*)muk_allocator_reallocate(a, buf->data, buf->capacity, new_size, alignment);
        if (data)
        {
            buf->data = data;
            buf->capacity = new_size;
        }
    }
    return MUK_RESULT_SUCCESS;
}

muk_result muk_buf_push_slow(muk_buf* buf, const muk_allocator* a, size_t alignment, muk_view view)
{
    muk_result r = muk_buf_ensure_for_view(buf, a, alignment, view.size, &view);
    if (r != MUK_RESULT_SUCCESS)
        return r;

    muk_buf_push_assume_capacity(buf, view);
    return MUK_RESULT_SUCCESS;
}

muk_result muk_buf_push_uninit_slow(
    muk_buf* buf, const muk_allocator* a, size_t alignment, size_t size, muk_span* out)
{
    muk_result r = muk_buf_ensure_unused_capacity(buf, a, alignment, size);
    if (r != MUK_RESULT_SUCCESS)
        return r;

    *out = muk_buf_push_uninit_assume_capacity(buf, size);
    return MUK_RESULT_SUCCESS;
}

muk_result muk_buf_push_fill(
    muk_buf* buf, const muk_allocator* a, size_t alignment, unsigned char byte, size_t size)
{
    muk_result r = muk_buf_ensure_unused_capacity(buf, a, alignment, size);
    if (r != MUK_RESULT_SUCCESS)
        return r;

    muk_buf_push_fill_assume_capacity(buf, byte, size);
    return MUK_RESULT_SUCCESS;
}


static int muk_buf_item_alignment_valid(size_t alignment, size_t item_alignment)
{
    return muk_alignment_is_valid(item_alignment) && item_alignment <= alignment;
}

muk_result muk_buf_align(muk_buf* buf, const muk_allocator* a, size_t alignment, size_t item_alignment)
{
    if (!muk_buf_item_alignment_valid(alignment, item_alignment))
        return MUK_RESULT_INVALID_ARGUMENT;

    return muk_buf_push_fill(buf, a, alignment, 0, muk_alignment_padding(buf->size, item_alignment));
}

muk_result muk_buf_push_aligned(
    muk_buf* buf, const muk_allocator* a, size_t alignment, muk_view view, size_t item_alignment, size_t* out_offset)
{
    size_t pad;
    muk_result r;

    if (!muk_buf_item_alignment_valid(alignment, item_alignment))
        return MUK_RESULT_INVALID_ARGUMENT;

    pad = muk_alignment_padding(buf->size, item_alignment);
    if (pad > MUK_SIZE_MAX - view.size)
        return MUK_RESULT_ALLOCATION_FAILED;

    r = muk_buf_ensure_for_view(buf, a, alignment, pad + view.size, &view);
    if (r != MUK_RESULT_SUCCESS)
        return r;

    muk_buf_push_fill_assume_capacity(buf, 0, pad);
    if (out_offset)
        *out_offset = buf->size;
    muk_buf_push_assume_capacity(buf, view);
    return MUK_RESULT_SUCCESS;
}

muk_result muk_buf_insert_uninit(
    muk_buf* buf, const muk_allocator* a, size_t alignment, size_t offset, size_t size, muk_span* out)
{
    muk_result r;

    if (offset > buf->size)
        return MUK_RESULT_OUT_OF_BOUNDS;

    if (size == 0)
    {
        *out = muk_span_new(NULL, 0);
        return MUK_RESULT_SUCCESS;
    }

    r = muk_buf_ensure_unused_capacity(buf, a, alignment, size);
    if (r != MUK_RESULT_SUCCESS)
        return r;

    muk_memory_copy_backward(buf->data + offset + size, buf->data + offset, buf->size - offset);
    buf->size += size;
    *out = muk_span_new(buf->data + offset, size);
    return MUK_RESULT_SUCCESS;
}

muk_result muk_buf_replace_range(
    muk_buf* buf, const muk_allocator* a, size_t alignment, size_t offset, size_t length, muk_view view)
{
    if (offset > buf->size || length > buf->size - offset)
        return MUK_RESULT_OUT_OF_BOUNDS;

    if (view.size == 0 && length == 0)
        return MUK_RESULT_SUCCESS;

    if (view.size > length)
    {
        muk_result r = muk_buf_ensure_unused_capacity(buf, a, alignment, view.size - length);
        if (r != MUK_RESULT_SUCCESS)
            return r;
    }

    if (view.size > length)
        muk_memory_copy_backward(
            buf->data + offset + view.size, buf->data + offset + length, buf->size - offset - length);
    else if (view.size < length)
        muk_memory_copy_forward(
            buf->data + offset + view.size, buf->data + offset + length, buf->size - offset - length);

    muk_memory_copy(buf->data + offset, view.data, view.size);
    buf->size = buf->size - length + view.size;
    return MUK_RESULT_SUCCESS;
}

muk_result muk_buf_insert(muk_buf* buf, const muk_allocator* a, size_t alignment, size_t offset, muk_view view)
{
    return muk_buf_replace_range(buf, a, alignment, offset, 0, view);
}

muk_result muk_buf_ordered_remove(muk_buf* buf, size_t offset, size_t size)
{
    if (offset > buf->size || size > buf->size - offset)
        return MUK_RESULT_OUT_OF_BOUNDS;

    if (size == 0)
        return MUK_RESULT_SUCCESS;

    muk_memory_copy_forward(buf->data + offset, buf->data + offset + size, buf->size - offset - size);
    buf->size -= size;
    return MUK_RESULT_SUCCESS;
}

muk_result muk_buf_swap_remove(muk_buf* buf, size_t offset, size_t size)
{
    size_t remaining, n;

    if (offset > buf->size || size > buf->size - offset)
        return MUK_RESULT_OUT_OF_BOUNDS;

    if (size == 0)
        return MUK_RESULT_SUCCESS;

    
    remaining = buf->size - offset - size;
    n = remaining < size ? remaining : size;

    muk_memory_copy_forward(buf->data + offset, buf->data + buf->size - n, n);
    buf->size -= size;
    return MUK_RESULT_SUCCESS;
}

muk_result muk_buf_read(const muk_buf* buf, size_t offset, void* dst, size_t size)
{
    if (offset > buf->size || size > buf->size - offset)
        return MUK_RESULT_OUT_OF_BOUNDS;

    if (size)
        muk_memory_copy(dst, buf->data + offset, size);
    return MUK_RESULT_SUCCESS;
}