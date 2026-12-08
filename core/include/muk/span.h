#ifndef MUK_SPAN_H
#define MUK_SPAN_H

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


static inline muk_span muk_span_new(void* data, const size_t size)
{
    muk_span s;
    s.data = (unsigned char*)data;
    s.size = size;
    return s;
}

static inline muk_view muk_view_new(const void* data, const size_t size)
{
    muk_view v;
    v.data = (const unsigned char*)data;
    v.size = size;
    return v;
}

static inline muk_view muk_span_as_view(const muk_span s)
{
    return muk_view_new(s.data, s.size);
}



#endif /* MUK_SPAN_H */