#ifndef MUK_ALLOCATOR_H
#define MUK_ALLOCATOR_H

#include <muk/bool.h>

#include <stddef.h>



typedef enum muk_allocator_result
{
    MUK_ALLOCATOR_RESULT_SUCCESS = 0,

    MUK_ALLOCATOR_RESULT_OUT_OF_MEMORY,
    MUK_ALLOCATOR_RESULT_INVALID_ARGUMENT,
    MUK_ALLOCATOR_RESULT_INVALID_ALIGNMENT,
    MUK_ALLOCATOR_RESULT_UNSUPPORTED_ALIGNMENT,
    MUK_ALLOCATOR_RESULT_UNSUPPORTED_OPERATION,
    MUK_ALLOCATOR_RESULT_INVALID_POINTER

} muk_allocator_result;


typedef muk_allocator_result (*muk_allocator_allocate_proc)(
    void* data,
    size_t size,
    size_t alignment,
    void** ptr
);

typedef muk_allocator_result (*muk_allocator_deallocate_proc)(
    void* data,
    void* ptr,
    size_t size,
    size_t alignment
);

typedef muk_allocator_result (*muk_allocator_reallocate_proc)(
    void* data,
    void* ptr,
    size_t old_size,
    size_t old_alignment,
    size_t new_size,
    size_t new_alignment,
    void **new_ptr
);

typedef muk_allocator_result (*muk_allocator_resize_proc)(
    void* data,
    void* ptr,
    size_t old_size,
    size_t new_size,
    size_t alignment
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


muk_allocator_result muk_allocator_allocate(
    muk_allocator* allocator,
    size_t size,
    size_t alignment,
    void** ptr
);

muk_allocator_result muk_allocator_deallocate(
    muk_allocator* allocator,
    void* ptr,
    size_t size,
    size_t alignment
);

muk_allocator_result muk_allocator_reallocate(
    muk_allocator* allocator,
    void* ptr,
    size_t old_size,
    size_t old_alignment,
    size_t new_size,
    size_t new_alignment,
    void** new_ptr
);

muk_allocator_result muk_allocator_resize(
    muk_allocator* allocator,
    void* ptr,
    size_t old_size,
    size_t new_size,
    size_t alignment
);


#endif /* MUK_ALLOCATOR_H */