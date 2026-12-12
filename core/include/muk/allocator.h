#ifndef MUK_ALLOCATOR_H
#define MUK_ALLOCATOR_H

#include <muk/bool.h>
#include <muk/compiler.h>

#include <stddef.h>



typedef struct muk_allocator_ops
{
    /* required */
    void* (*allocate)(void* data, size_t size, size_t alignment);
    void  (*deallocate)(void* data, void* ptr, size_t size, size_t alignment);

    /* optional */
    void* (*reallocate)(void* data, void* ptr, size_t old_size, size_t new_size, size_t alignment);
    muk_bool (*resize)(void* data, void* ptr, size_t old_size, size_t new_size, size_t alignment);
} muk_allocator_ops;


typedef struct muk_allocator
{
    const muk_allocator_ops* ops;
    void* data;
} muk_allocator;


MUK_INLINE void* muk_allocator_allocate(const muk_allocator* a, size_t size, size_t alignment)
{
    return a->ops->allocate(a->data, size, alignment);
}

MUK_INLINE void muk_allocator_deallocate(const muk_allocator* a, void* ptr, size_t size, size_t alignment)
{
    if (ptr)
        a->ops->deallocate(a->data, ptr, size, alignment);
}

MUK_INLINE muk_bool muk_allocator_resize(
    const muk_allocator* a, void* ptr, size_t old_size, size_t new_size, size_t alignment)
{
    return a->ops->resize
        ? a->ops->resize(a->data, ptr, old_size, new_size, alignment)
        : muk_false;
}

void* muk_allocator_reallocate(
    const muk_allocator* a, void* ptr, size_t old_size, size_t new_size, size_t alignment);


#endif /* MUK_ALLOCATOR_H */