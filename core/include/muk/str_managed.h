#ifndef MUK_STR_MANAGED_H
#define MUK_STR_MANAGED_H

#include <muk/str.h>
#include <muk/utf8.h>



typedef struct muk_str_managed
{
    muk_str str;
    muk_allocator allocator;
} muk_str_managed;


MUK_INLINE muk_str_managed muk_str_managed_new(const muk_allocator* a)
{
    muk_str_managed m;
    m.str = muk_str_new();
    m.allocator = *a;
    return m;
}

MUK_INLINE muk_result muk_str_managed_new_capacity(muk_str_managed* m, const muk_allocator* a, size_t capacity)
{
    m->allocator = *a;
    return muk_str_new_capacity(&m->str, &m->allocator, capacity);
}

MUK_INLINE muk_result muk_str_managed_new_from_view(muk_str_managed* m, const muk_allocator* a, muk_view v)
{
    m->allocator = *a;
    return muk_str_new_from_view(&m->str, &m->allocator, v);
}

MUK_INLINE void muk_str_managed_delete(muk_str_managed* m)
{
    muk_str_delete(&m->str, &m->allocator);
}

MUK_INLINE muk_result muk_str_managed_clone(const muk_str_managed* src, muk_str_managed* out)
{
    out->allocator = src->allocator;
    return muk_str_clone(&src->str, &src->allocator, &out->str);
}

MUK_INLINE muk_str_managed muk_str_to_managed(muk_str* s, const muk_allocator* a)
{
    muk_str_managed m;
    m.str = *s;
    m.allocator = *a;
    *s = muk_str_new();
    return m;
}

MUK_INLINE muk_str muk_str_managed_to_unmanaged(muk_str_managed* m)
{
    muk_str s = m->str;
    m->str = muk_str_new();
    return s;
}


MUK_INLINE muk_view muk_str_managed_to_view(const muk_str_managed* m)
{
    return muk_str_to_view(&m->str);
}

MUK_INLINE muk_span muk_str_managed_to_span(muk_str_managed* m)
{
    return muk_str_to_span(&m->str);
}

MUK_INLINE void muk_str_managed_clear(muk_str_managed* m)
{
    muk_str_clear(&m->str);
}

MUK_INLINE muk_result muk_str_managed_truncate(muk_str_managed* m, size_t new_size)
{
    return muk_str_truncate(&m->str, new_size);
}

MUK_INLINE muk_result muk_str_managed_cstr(muk_str_managed* m, const char** out)
{
    return muk_str_cstr(&m->str, &m->allocator, out);
}


MUK_INLINE muk_result muk_str_managed_push(muk_str_managed* m, muk_view v)
{
    return muk_str_push(&m->str, &m->allocator, v);
}

MUK_INLINE muk_result muk_str_managed_push_cstr(muk_str_managed* m, const char* cstr)
{
    return muk_str_push_cstr(&m->str, &m->allocator, cstr);
}

MUK_INLINE muk_result muk_str_managed_push_char(muk_str_managed* m, char c)
{
    return muk_str_push_char(&m->str, &m->allocator, c);
}

MUK_INLINE muk_result muk_str_managed_push_repeat(muk_str_managed* m, char c, size_t count)
{
    return muk_str_push_repeat(&m->str, &m->allocator, c, count);
}

MUK_INLINE muk_result muk_str_managed_push_ulong(muk_str_managed* m, unsigned long value, unsigned base)
{
    return muk_str_push_ulong(&m->str, &m->allocator, value, base);
}

MUK_INLINE muk_result muk_str_managed_push_long(muk_str_managed* m, long value, unsigned base)
{
    return muk_str_push_long(&m->str, &m->allocator, value, base);
}

MUK_INLINE muk_result muk_str_managed_push_codepoint(muk_str_managed* m, unsigned long cp)
{
    return muk_str_push_codepoint(&m->str, &m->allocator, cp);
}


MUK_INLINE muk_result muk_str_managed_insert(muk_str_managed* m, size_t offset, muk_view v)
{
    return muk_str_insert(&m->str, &m->allocator, offset, v);
}

MUK_INLINE muk_result muk_str_managed_replace_range(muk_str_managed* m, size_t offset, size_t length, muk_view v)
{
    return muk_str_replace_range(&m->str, &m->allocator, offset, length, v);
}

MUK_INLINE muk_result muk_str_managed_remove(muk_str_managed* m, size_t offset, size_t length)
{
    return muk_str_remove(&m->str, offset, length);
}



#endif /* MUK_STR_MANAGED_H */