#ifndef MUK_SPAN_H
#define MUK_SPAN_H

#include <muk/compiler.h>
#include <muk/result.h>

#include <stddef.h>



typedef struct muk_span
{
    unsigned char* data;
    size_t size;
} muk_span;

typedef struct muk_view
{
    const unsigned char* data;
    size_t size;
} muk_view;


MUK_INLINE muk_span muk_span_new(void* data, size_t size)
{
    muk_span s;
    s.data = (unsigned char*)data;
    s.size = size;
    return s;
}

MUK_INLINE muk_view muk_view_new(const void* data, size_t size)
{
    muk_view v;
    v.data = (const unsigned char*)data;
    v.size = size;
    return v;
}

MUK_INLINE muk_view muk_span_as_view(const muk_span s)
{
    return muk_view_new(s.data, s.size);
}

MUK_INLINE muk_result muk_span_slice(muk_span s, size_t offset, size_t size, muk_span* out)
{
    if (offset > s.size || size > s.size - offset)
        return MUK_RESULT_OUT_OF_BOUNDS;

    *out = muk_span_new(s.data + offset, size);
    return MUK_RESULT_SUCCESS;
}

MUK_INLINE muk_result muk_view_slice(muk_view v, size_t offset, size_t size, muk_view* out)
{
    if (offset > v.size || size > v.size - offset)
        return MUK_RESULT_OUT_OF_BOUNDS;

    *out = muk_view_new(v.data + offset, size);
    return MUK_RESULT_SUCCESS;
}



#endif /* MUK_SPAN_H */