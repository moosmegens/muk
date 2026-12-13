#ifndef MUK_STR_H
#define MUK_STR_H

#include <muk/ascii.h>
#include <muk/bool.h>
#include <muk/buf.h>
#include <muk/compiler.h>
#include <muk/memory.h>
#include <muk/result.h>
#include <muk/span.h>

#include <stddef.h>



size_t muk_cstr_length(const char* cstr);

muk_view muk_view_from_cstr(const char* cstr);

#define MUK_STR_LIT(literal) muk_view_new((literal), sizeof(literal) - 1)


muk_bool muk_str_equals(muk_view a, muk_view b);
muk_bool muk_str_equals_nocase(muk_view a, muk_view b);

int muk_str_compare(muk_view a, muk_view b);

muk_bool muk_str_starts_with(muk_view v, muk_view prefix);
muk_bool muk_str_ends_with(muk_view v, muk_view suffix);


muk_bool muk_str_find(muk_view v, muk_view needle, size_t* out);
muk_bool muk_str_rfind(muk_view v, muk_view needle, size_t* out);
muk_bool muk_str_find_byte(muk_view v, unsigned char byte, size_t* out);
muk_bool muk_str_contains(muk_view v, muk_view needle);

size_t muk_str_count(muk_view v, muk_view needle);

muk_view muk_str_trim_left(muk_view v);
muk_view muk_str_trim_right(muk_view v);
muk_view muk_str_trim(muk_view v);

muk_bool muk_str_strip_prefix(muk_view v, muk_view prefix, muk_view* out);
muk_bool muk_str_strip_suffix(muk_view v, muk_view suffix, muk_view* out);

unsigned long muk_str_hash(muk_view v);

void muk_str_to_lower(muk_span s);
void muk_str_to_upper(muk_span s);


typedef struct muk_str_split_iterator
{
    muk_view rest;
    muk_view delimiter;
    muk_bool done;
} muk_str_split_iterator;

muk_str_split_iterator muk_str_split_new(muk_view v, muk_view delimiter);
muk_bool muk_str_split_next(muk_str_split_iterator* it, muk_view* out);


muk_result muk_str_parse_ulong(muk_view v, unsigned base, unsigned long* out);
muk_result muk_str_parse_long(muk_view v, unsigned base, long* out);


typedef muk_buf muk_str;

#define MUK_STR_ALIGNMENT 1


MUK_INLINE muk_str muk_str_new(void)
{
    return muk_buf_new();
}

MUK_INLINE muk_result muk_str_new_capacity(muk_str* s, const muk_allocator* a, size_t capacity)
{
    return muk_buf_new_capacity(s, a, MUK_STR_ALIGNMENT, capacity);
}

MUK_INLINE muk_result muk_str_new_from_view(muk_str* s, const muk_allocator* a, muk_view v)
{
    muk_result r = muk_buf_new_capacity(s, a, MUK_STR_ALIGNMENT, v.size);
    if (r == MUK_RESULT_SUCCESS)
        muk_buf_push_assume_capacity(s, v);
    return r;
}

MUK_INLINE void muk_str_delete(muk_str* s, const muk_allocator* a)
{
    muk_buf_delete(s, a, MUK_STR_ALIGNMENT);
}

MUK_INLINE muk_result muk_str_clone(const muk_str* src, const muk_allocator* a, muk_str* out)
{
    return muk_buf_clone(src, a, MUK_STR_ALIGNMENT, out);
}

MUK_INLINE muk_view muk_str_to_view(const muk_str* s)
{
    return muk_buf_to_view(s);
}

MUK_INLINE muk_span muk_str_to_span(muk_str* s)
{
    return muk_buf_to_span(s);
}

MUK_INLINE void muk_str_clear(muk_str* s)
{
    muk_buf_clear_retaining_capacity(s);
}

MUK_INLINE muk_result muk_str_truncate(muk_str* s, size_t new_size)
{
    return muk_buf_shrink_retaining_capacity(s, new_size);
}


MUK_INLINE muk_result muk_str_push(muk_str* s, const muk_allocator* a, muk_view v)
{
    return muk_buf_push(s, a, MUK_STR_ALIGNMENT, v);
}

muk_result muk_str_push_cstr(muk_str* s, const muk_allocator* a, const char* cstr);

muk_result muk_str_push_char(muk_str* s, const muk_allocator* a, char c);

muk_result muk_str_push_repeat(muk_str* s, const muk_allocator* a, char c, size_t count);

muk_result muk_str_push_ulong(muk_str* s, const muk_allocator* a, unsigned long value, unsigned base);
muk_result muk_str_push_long(muk_str* s, const muk_allocator* a, long value, unsigned base);


MUK_INLINE muk_result muk_str_insert(muk_str* s, const muk_allocator* a, size_t offset, muk_view v)
{
    return muk_buf_insert(s, a, MUK_STR_ALIGNMENT, offset, v);
}

MUK_INLINE muk_result muk_str_replace_range(
    muk_str* s, const muk_allocator* a, size_t offset, size_t length, muk_view v)
{
    return muk_buf_replace_range(s, a, MUK_STR_ALIGNMENT, offset, length, v);
}

MUK_INLINE muk_result muk_str_remove(muk_str* s, size_t offset, size_t length)
{
    return muk_buf_ordered_remove(s, offset, length);
}


muk_result muk_str_cstr(muk_str* s, const muk_allocator* a, const char** out);

#endif /* MUK_STR_H */