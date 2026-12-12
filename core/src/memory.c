#include <muk/memory.h>

void muk_memory_copy(void* dst, const void* src, size_t size)
{
    unsigned char* d = (unsigned char*)dst;
    const unsigned char* s = (const unsigned char*)src;

    while (size--)
        *d++ = *s++;
}

void muk_memory_move(void* dst, const void* src, size_t size)
{
    unsigned char* d = (unsigned char*)dst;
    const unsigned char* s = (const unsigned char*)src;

    if (d <= s)
    {
        while (size--)
            *d++ = *s++;
    }
    else
    {
        d += size;
        s += size;
        while (size--)
            *--d = *--s;
    }
}

void muk_memory_fill(void* dst, unsigned char value, size_t size)
{
    unsigned char* d = (unsigned char*)dst;

    while (size--)
        *d++ = value;
}