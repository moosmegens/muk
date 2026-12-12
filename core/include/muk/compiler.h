#ifndef MUK_COMPILER_H
#define MUK_COMPILER_H



#if defined(__clang__)
    #define MUK_COMPILER_CLANG 1
#elif defined(__GNUC__)
    #define MUK_COMPILER_GCC 1
#elif defined(_MSC_VER)
    #define MUK_COMPILER_MSVC 1
#endif

#ifndef MUK_COMPILER_CLANG
    #define MUK_COMPILER_CLANG 0
#endif
#ifndef MUK_COMPILER_GCC
    #define MUK_COMPILER_GCC 0
#endif
#ifndef MUK_COMPILER_MSVC
    #define MUK_COMPILER_MSVC 0
#endif

#define MUK_COMPILER_GNU_LIKE (MUK_COMPILER_GCC || MUK_COMPILER_CLANG)

#ifndef MUK_COMPILER_EXTENSIONS
    #define MUK_COMPILER_EXTENSIONS 0
#endif

#define MUK_EXT_GNU  (MUK_COMPILER_EXTENSIONS && MUK_COMPILER_GNU_LIKE)
#define MUK_EXT_MSVC (MUK_COMPILER_EXTENSIONS && MUK_COMPILER_MSVC)


#ifndef __cplusplus

    #ifndef __STDC_VERSION__

        #define MUK_C       1
        #define MUK_C_89    1
        #define MUK_C_90    1

    #else /* ifndef __STDC_VERSION__ */

        #if __STDC_VERSION__ == 199409L
            #define MUK_C_95    1
            #define MUK_C       1
        #endif

        #if __STDC_VERSION__ == 199901L
            #define MUK_C_99    1
            #define MUK_C       1
        #endif

        #if __STDC_VERSION__ == 201112L
            #define MUK_C_11    1
            #define MUK_C       1
        #endif

        #if __STDC_VERSION__ == 201710L
            #define MUK_C_17    1
            #define MUK_C       1
        #endif

        #if __STDC_VERSION__ == 202311L
            #define MUK_C_23    1
            #define MUK_C       1
        #endif

    #endif


    #ifndef MUK_C_89
        #define MUK_C_89 0
    #endif

    #ifndef MUK_C_90
        #define MUK_C_90 0
    #endif

    #ifndef MUK_C_95
        #define MUK_C_95 0
    #endif

    #ifndef MUK_C_99
        #define MUK_C_99 0
    #endif

    #ifndef MUK_C_11
        #define MUK_C_11 0
    #endif

    #ifndef MUK_C_17
        #define MUK_C_17 0
    #endif

    #ifndef MUK_C_23
        #define MUK_C_23 0
    #endif

#else /* ifndef __cplusplus */

    #define MUK_CPP 1

    #if __cplusplus == 199711L
        #define MUK_CPP_PRE11   1
    #endif

    #if __cplusplus == 201103L
        #define MUK_CPP_11      1
    #endif

    #if __cplusplus == 201402L
        #define MUK_CPP_14      1
    #endif

    #if __cplusplus == 201703L
        #define MUK_CPP_17      1
    #endif

    #if __cplusplus == 202002L
        #define MUK_CPP_20      1
    #endif

    #if __cplusplus == 202302L
        #define MUK_CPP_23      1
    #endif

    #if __cplusplus == 202603L
        #define MUK_CPP_26      1
    #endif


    #ifndef MUK_CPP_PRE11
        #define MUK_CPP_PRE11   0
    #endif

    #ifndef MUK_CPP_11
        #define MUK_CPP_11      0
    #endif

    #ifndef MUK_CPP_14
        #define MUK_CPP_14      0
    #endif

    #ifndef MUK_CPP_17
        #define MUK_CPP_17      0
    #endif

    #ifndef MUK_CPP_20
        #define MUK_CPP_20      0
    #endif

    #ifndef MUK_CPP_23
        #define MUK_CPP_23      0
    #endif

    #ifndef MUK_CPP_26
        #define MUK_CPP_26      0
    #endif

#endif /* else ifndef __cplusplus */

#ifndef MUK_C
    #define MUK_C 0
#endif

#ifndef MUK_CPP
    #define MUK_CPP 0
#endif


#ifndef MUK_INLINE
    #if MUK_EXT_GNU
        #define MUK_INLINE static __inline__
    #elif MUK_EXT_MSVC
        #define MUK_INLINE static __inline
    #elif MUK_HAS_C99
        #define MUK_INLINE static inline
    #else
        #define MUK_INLINE static
    #endif
#endif

#ifndef MUK_NOINLINE
    #if MUK_EXT_GNU
        #define MUK_NOINLINE __attribute__((noinline))
    #elif MUK_EXT_MSVC
        #define MUK_NOINLINE __declspec(noinline)
    #else
        #define MUK_NOINLINE
    #endif
#endif

#ifndef MUK_COLD
    #if MUK_EXT_GNU
        #define MUK_COLD __attribute__((cold, noinline))
    #else
        #define MUK_COLD MUK_NOINLINE
    #endif
#endif

#ifndef MUK_LIKELY
    #if MUK_EXT_GNU
        #define MUK_LIKELY(x) __builtin_expect(!!(x), 1)
    #else
        #define MUK_LIKELY(x) (x)
    #endif
#endif

#ifndef MUK_UNLIKELY
    #if MUK_EXT_GNU
        #define MUK_UNLIKELY(x) __builtin_expect(!!(x), 0)
    #else
        #define MUK_UNLIKELY(x) (x)
    #endif
#endif



#endif /* MUK_COMPILER_H */