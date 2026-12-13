#include <muk/memory.h>

void muk_memory_copy_forward(void* dst, const void* src, size_t size)
{
    unsigned char* d = (unsigned char*)dst;
    const unsigned char* s = (const unsigned char*)src;

    if (size == 0)
        return;

    while (size--)
        *d++ = *s++;
}

void muk_memory_copy_backward(void* dst, const void* src, size_t size)
{
    unsigned char* d;
    const unsigned char* s;

    if (size == 0)
        return;

    d = (unsigned char*)dst + size;
    s = (const unsigned char*)src + size;
    while (size--)
        *--d = *--s;
}

void muk_memory_move(void* dst, const void* src, size_t size)
{
    const unsigned char* d = (const unsigned char*)dst;
    const unsigned char* s = (const unsigned char*)src;
    size_t i;

    if (size == 0)
        return;

    for (i = 1; i < size; ++i)
    {
        if (d == s + i)
        {
            muk_memory_copy_backward(dst, src, size);
            return;
        }
    }

    muk_memory_copy_forward(dst, src, size);
}

void muk_memory_fill(void* dst, unsigned char value, size_t size)
{
    unsigned char* d = (unsigned char*)dst;

    if (size == 0)
        return;

    while (size--)
        *d++ = value;
}

int muk_memory_compare(const void* a, const void* b, size_t size)
{
    const unsigned char* x = (const unsigned char*)a;
    const unsigned char* y = (const unsigned char*)b;

    if (size == 0)
        return 0;

    while (size--)
    {
        if (*x != *y)
            return *x < *y ? -1 : 1;

        ++x;
        ++y;
    }
    return 0;
}