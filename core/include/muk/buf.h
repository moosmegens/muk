#ifndef MUK_BUF_H
#define MUK_BUF_H

#include <muk/align.h>
#include <muk/allocator.h>
#include <muk/compiler.h>
#include <muk/memory.h>
#include <muk/result.h>
#include <muk/span.h>

#include <stddef.h>



typedef struct muk_buf
{
    unsigned char* data;
    size_t size;
    size_t capacity;
} muk_buf;


typedef size_t (*muk_buf_growth_proc)(void* state, size_t current_bytes, size_t needed_bytes);

typedef struct muk_buf_growth_policy
{
    muk_buf_growth_proc proc;
    void* state;
} muk_buf_growth_policy;


muk_buf_growth_policy muk_buf_growth_policy_default(void);

muk_buf_growth_policy muk_buf_growth_policy_exact(void);


MUK_INLINE muk_buf muk_buf_new(void)
{
    muk_buf b;
    b.data = NULL;
    b.size = 0;
    b.capacity = 0;
    return b;
}

muk_result muk_buf_new_capacity(muk_buf* buf, const muk_allocator* a, size_t alignment, size_t capacity);

MUK_INLINE void muk_buf_delete(muk_buf* buf, const muk_allocator* a, size_t alignment)
{
    muk_allocator_deallocate(a, buf->data, buf->capacity, alignment);
    *buf = muk_buf_new();
}

MUK_INLINE muk_buf muk_buf_from_owned_span(muk_span span)
{
    muk_buf b;
    b.data = span.data;
    b.size = span.size;
    b.capacity = span.size;
    return b;
}

muk_result muk_buf_to_owned_span(muk_buf* buf, const muk_allocator* a, size_t alignment, muk_span* out);

MUK_INLINE void muk_buf_owned_span_delete(const muk_allocator* a, size_t alignment, muk_span span)
{
    muk_allocator_deallocate(a, span.data, span.size, alignment);
}

muk_result muk_buf_clone(const muk_buf* src, const muk_allocator* a, size_t alignment, muk_buf* out);

muk_result muk_buf_ensure_total_capacity_with(
    muk_buf* buf, const muk_allocator* a, size_t alignment, size_t needed, const muk_buf_growth_policy* policy);

muk_result muk_buf_ensure_unused_capacity_with(
    muk_buf* buf, const muk_allocator* a, size_t alignment, size_t additional, const muk_buf_growth_policy* policy);

MUK_INLINE muk_result muk_buf_ensure_total_capacity(
    muk_buf* buf, const muk_allocator* a, size_t alignment, size_t needed)
{
    return muk_buf_ensure_total_capacity_with(buf, a, alignment, needed, NULL);
}

MUK_INLINE muk_result muk_buf_ensure_unused_capacity(
    muk_buf* buf, const muk_allocator* a, size_t alignment, size_t additional)
{
    return muk_buf_ensure_unused_capacity_with(buf, a, alignment, additional, NULL);
}

muk_result muk_buf_ensure_total_capacity_precise(
    muk_buf* buf, const muk_allocator* a, size_t alignment, size_t needed);

muk_result muk_buf_resize(muk_buf* buf, const muk_allocator* a, size_t alignment, size_t new_size);

muk_result muk_buf_resize_uninit(muk_buf* buf, const muk_allocator* a, size_t alignment, size_t new_size);

muk_result muk_buf_shrink_and_free(muk_buf* buf, const muk_allocator* a, size_t alignment, size_t new_size);

MUK_INLINE muk_result muk_buf_shrink_retaining_capacity(muk_buf* buf, size_t new_size)
{
    if (new_size > buf->size)
        return MUK_RESULT_OUT_OF_BOUNDS;

    buf->size = new_size;
    return MUK_RESULT_SUCCESS;
}

MUK_INLINE void muk_buf_clear_retaining_capacity(muk_buf* buf)
{
    buf->size = 0;
}

MUK_INLINE void muk_buf_expand_to_capacity(muk_buf* buf)
{
    buf->size = buf->capacity;
}

MUK_INLINE void muk_buf_push_assume_capacity(muk_buf* buf, muk_view view)
{
    if (view.size == 0)
        return;

    muk_memory_copy(buf->data + buf->size, view.data, view.size);
    buf->size += view.size;
}

MUK_INLINE void muk_buf_push_fill_assume_capacity(muk_buf* buf, unsigned char byte, size_t size)
{
    if (size == 0)
        return;

    muk_memory_fill(buf->data + buf->size, byte, size);
    buf->size += size;
}

MUK_INLINE muk_span muk_buf_push_uninit_assume_capacity(muk_buf* buf, size_t size)
{
    muk_span s = muk_span_new(size ? buf->data + buf->size : NULL, size);
    buf->size += size;
    return s;
}

MUK_COLD muk_result muk_buf_push_slow(
    muk_buf* buf, const muk_allocator* a, size_t alignment, muk_view view);

MUK_COLD muk_result muk_buf_push_uninit_slow(
    muk_buf* buf, const muk_allocator* a, size_t alignment, size_t size, muk_span* out);

MUK_INLINE muk_result muk_buf_push(muk_buf* buf, const muk_allocator* a, size_t alignment, muk_view view)
{
    if (MUK_LIKELY(view.size <= buf->capacity - buf->size))
    {
        muk_buf_push_assume_capacity(buf, view);
        return MUK_RESULT_SUCCESS;
    }

    return muk_buf_push_slow(buf, a, alignment, view);
}

MUK_INLINE muk_result muk_buf_push_uninit(
    muk_buf* buf, const muk_allocator* a, size_t alignment, size_t size, muk_span* out)
{
    if (MUK_LIKELY(size <= buf->capacity - buf->size))
    {
        *out = muk_buf_push_uninit_assume_capacity(buf, size);
        return MUK_RESULT_SUCCESS;
    }

    return muk_buf_push_uninit_slow(buf, a, alignment, size, out);
}

muk_result muk_buf_push_fill(
    muk_buf* buf, const muk_allocator* a, size_t alignment, unsigned char byte, size_t size);

MUK_INLINE muk_result muk_buf_push_zeroed(muk_buf* buf, const muk_allocator* a, size_t alignment, size_t size)
{
    return muk_buf_push_fill(buf, a, alignment, 0, size);
}

muk_result muk_buf_align(muk_buf* buf, const muk_allocator* a, size_t alignment, size_t item_alignment);

muk_result muk_buf_push_aligned(
    muk_buf* buf, const muk_allocator* a, size_t alignment, muk_view view, size_t item_alignment, size_t* out_offset);

#define MUK_BUF_PUSH_OBJ(buf, a, alignment, obj) \
    muk_buf_push((buf), (a), (alignment), muk_view_new(&(obj), sizeof(obj)))

muk_result muk_buf_insert(
    muk_buf* buf, const muk_allocator* a, size_t alignment, size_t offset, muk_view view);

muk_result muk_buf_insert_uninit(
    muk_buf* buf, const muk_allocator* a, size_t alignment, size_t offset, size_t size, muk_span* out);

muk_result muk_buf_replace_range(
    muk_buf* buf, const muk_allocator* a, size_t alignment, size_t offset, size_t length, muk_view view);

muk_result muk_buf_ordered_remove(muk_buf* buf, size_t offset, size_t size);

muk_result muk_buf_swap_remove(muk_buf* buf, size_t offset, size_t size);


MUK_INLINE muk_result muk_buf_pop(muk_buf* buf, size_t size, void* out)
{
    if (size > buf->size)
        return MUK_RESULT_OUT_OF_BOUNDS;

    buf->size -= size;
    if (out && size)
        muk_memory_copy(out, buf->data + buf->size, size);

    return MUK_RESULT_SUCCESS;
}

muk_result muk_buf_read(const muk_buf* buf, size_t offset, void* dst, size_t size);

MUK_INLINE muk_view muk_buf_to_view(const muk_buf* buf)
{
    return muk_view_new(buf->data, buf->size);
}

MUK_INLINE muk_span muk_buf_to_span(muk_buf* buf)
{
    return muk_span_new(buf->data, buf->size);
}

MUK_INLINE muk_span muk_buf_tail(muk_buf* buf)
{
    return muk_span_new(buf->capacity > buf->size ? buf->data + buf->size : NULL, buf->capacity - buf->size);
}

MUK_INLINE muk_span muk_buf_allocated(muk_buf* buf)
{
    return muk_span_new(buf->data, buf->capacity);
}



#endif /* MUK_BUF_H */