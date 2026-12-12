#ifndef MUK_MEMORY_H
#define MUK_MEMORY_H

#include <stddef.h>



void muk_memory_copy(void* dst, const void* src, size_t size);

void muk_memory_move(void* dst, const void* src, size_t size);

void muk_memory_fill(void* dst, unsigned char value, size_t size);

#endif /* MUK_MEMORY_H */