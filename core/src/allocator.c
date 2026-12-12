#include <muk/allocator.h>
#include <muk/memory.h>



void* muk_allocator_reallocate(
    const muk_allocator* a, void* ptr, size_t old_size, size_t new_size, size_t alignment)
{
    void* new_ptr;

    if (!ptr)
        return a->ops->allocate(a->data, new_size, alignment);

    if (a->ops->reallocate)
        return a->ops->reallocate(a->data, ptr, old_size, new_size, alignment);

    if (muk_allocator_resize(a, ptr, old_size, new_size, alignment))
        return ptr;

    new_ptr = a->ops->allocate(a->data, new_size, alignment);
    if (!new_ptr)
        return NULL;

    muk_memory_copy(new_ptr, ptr, old_size < new_size ? old_size : new_size);
    a->ops->deallocate(a->data, ptr, old_size, alignment);
    return new_ptr;
}