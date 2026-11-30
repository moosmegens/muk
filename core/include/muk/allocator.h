#ifndef MUK_ALLOCATOR_H
#define MUK_ALLOCATOR_H

#include <muk/bool.h>

#include <stddef.h>



typedef void *(*muk_allocator_allocate_proc)(
    void *data,
    size_t size,
    size_t alignment
);

typedef void (*muk_allocator_deallocate_proc)(
    void *data,
    void *ptr,
    size_t size,
    size_t alignment
);

typedef void *(*muk_allocator_reallocate_proc)(
    void *data,
    void *ptr,
    size_t old_size,
    size_t old_alignment,
    size_t new_size,
    size_t new_alignment
);

typedef muk_bool (*muk_allocator_resize_proc)(
    void *data,
    void *ptr,
    size_t old_size,
    size_t old_alignment,
    size_t new_size,
    size_t new_alignment
);

typedef struct muk_allocator_ops
{
    muk_allocator_allocate_proc           allocate;
    muk_allocator_deallocate_proc         deallocate;

    /* can be null */
    muk_allocator_reallocate_proc         reallocate;
    muk_allocator_resize_proc             resize;
    /*             */
} muk_allocator_ops;


typedef struct muk_allocator
{
    const muk_allocator_ops* ops;
    void* data;
} muk_allocator;



#endif /* MUK_ALLOCATOR_H */