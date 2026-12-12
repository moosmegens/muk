#ifndef MUK_RESULT_H
#define MUK_RESULT_H



typedef enum muk_result
{
    MUK_RESULT_SUCCESS = 0,

    MUK_RESULT_ALLOCATION_FAILED,
    MUK_RESULT_OUT_OF_BOUNDS,
    MUK_RESULT_INVALID_ARGUMENT
} muk_result;



#endif /* MUK_RESULT_H */