#ifndef MUK_MEMORY_H
#define MUK_MEMORY_H

#include <muk/compiler.h>

#include <stddef.h>



#define MUK_SIZE_MAX ((size_t)-1)



void muk_memory_copy_forward(void* dst, const void* src, size_t size);
void muk_memory_copy_backward(void* dst, const void* src, size_t size);
void muk_memory_move(void* dst, const void* src, size_t size);

MUK_INLINE void muk_memory_copy(void* dst, const void* src, size_t size)
{
    muk_memory_copy_forward(dst, src, size);
}

void muk_memory_fill(void* dst, unsigned char value, size_t size);

int muk_memory_compare(const void* a, const void* b, size_t size);

#endif /* MUK_MEMORY_H */