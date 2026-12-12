#ifndef MUK_ALIGN_H
#define MUK_ALIGN_H

#include <muk/bool.h>
#include <muk/compiler.h>

#include <stddef.h>
#include <stdint.h>



#ifndef MUK_ALIGNOF
    #if MUK_C_11
        #define MUK_ALIGNOF(type) _Alignof(type)
    #elif MUK_COMPILER_GNU_LIKE
        #define MUK_ALIGNOF(type) __alignof__(type)
    #elif MUK_COMPILER_MSVC
        #define MUK_ALIGNOF(type) __alignof(type)
    #else
        #define MUK_ALIGNOF(type) offsetof(struct { char muk_c_; type muk_t_; }, muk_t_)
    #endif
#endif


MUK_INLINE muk_bool muk_alignment_is_valid(size_t alignment)
{
    return alignment != 0 && (alignment & (alignment - 1)) == 0;
}

MUK_INLINE size_t muk_alignment_padding(size_t value, size_t alignment)
{
    return (alignment - (value & (alignment - 1))) & (alignment - 1);
}


#endif /* MUK_ALIGN_H */