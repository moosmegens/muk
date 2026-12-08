#include <muk/memory.h>

void muk_memory_copy(void* dst, const void* src, size_t size)
{
    unsigned char* d = (unsigned char*)dst;
    const unsigned char* s = (const unsigned char*)src;

    while (size--)
        *d++ = *s++;
}