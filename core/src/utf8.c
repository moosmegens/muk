#include <muk/utf8.h>



#define MUK_UTF8_IS_CONT(b) (((b) & 0xC0) == 0x80)


size_t muk_utf8_encoded_length(unsigned long cp)
{
    if (cp > 0x10FFFFUL || (cp >= 0xD800UL && cp <= 0xDFFFUL))
        return 0;

    if (cp < 0x80UL)
        return 1;

    if (cp < 0x800UL)
        return 2;

    if (cp < 0x10000UL)
        return 3;

    return 4;
}

muk_result muk_utf8_encode(unsigned long cp, unsigned char out[MUK_UTF8_MAX_LENGTH], size_t* length)
{
    size_t n = muk_utf8_encoded_length(cp);

    switch (n)
    {
    case 1:
        out[0] = (unsigned char)cp;
        break;

    case 2:
        out[0] = (unsigned char)(0xC0UL | (cp >> 6));
        out[1] = (unsigned char)(0x80UL | (cp & 0x3FUL));
        break;

    case 3:
        out[0] = (unsigned char)(0xE0UL | (cp >> 12));
        out[1] = (unsigned char)(0x80UL | ((cp >> 6) & 0x3FUL));
        out[2] = (unsigned char)(0x80UL | (cp & 0x3FUL));
        break;

    case 4:
        out[0] = (unsigned char)(0xF0UL | (cp >> 18));
        out[1] = (unsigned char)(0x80UL | ((cp >> 12) & 0x3FUL));
        out[2] = (unsigned char)(0x80UL | ((cp >> 6) & 0x3FUL));
        out[3] = (unsigned char)(0x80UL | (cp & 0x3FUL));
        break;

    default:
        return MUK_RESULT_INVALID_ARGUMENT;
    }

    *length = n;
    return MUK_RESULT_SUCCESS;
}

muk_result muk_utf8_decode(muk_view v, size_t* offset, unsigned long* codepoint)
{
    size_t i = *offset;
    size_t remaining;
    unsigned char b0;

    if (i >= v.size)
        return MUK_RESULT_OUT_OF_BOUNDS;

    remaining = v.size - i;
    b0 = v.data[i];

    if (b0 < 0x80)
    {
        *codepoint = b0;
        *offset = i + 1;
        return MUK_RESULT_SUCCESS;
    }

    if (b0 >= 0xC2 && b0 <= 0xDF)
    {
        unsigned char b1;

        if (remaining < 2)
            return MUK_RESULT_INVALID_ARGUMENT;

        b1 = v.data[i + 1];
        if (!MUK_UTF8_IS_CONT(b1))
            return MUK_RESULT_INVALID_ARGUMENT;

        *codepoint = ((unsigned long)(b0 & 0x1F) << 6) | (unsigned long)(b1 & 0x3F);
        *offset = i + 2;
        return MUK_RESULT_SUCCESS;
    }

    if (b0 >= 0xE0 && b0 <= 0xEF)
    {
        unsigned char b1, b2;
        unsigned char lo = 0x80;
        unsigned char hi = 0xBF;

        if (remaining < 3)
            return MUK_RESULT_INVALID_ARGUMENT;

        if (b0 == 0xE0)
            lo = 0xA0;
        else if (b0 == 0xED)
            hi = 0x9F;

        b1 = v.data[i + 1];
        b2 = v.data[i + 2];
        if (b1 < lo || b1 > hi || !MUK_UTF8_IS_CONT(b2))
            return MUK_RESULT_INVALID_ARGUMENT;

        *codepoint = ((unsigned long)(b0 & 0x0F) << 12)
                   | ((unsigned long)(b1 & 0x3F) << 6)
                   |  (unsigned long)(b2 & 0x3F);

        *offset = i + 3;
        return MUK_RESULT_SUCCESS;
    }

    if (b0 >= 0xF0 && b0 <= 0xF4)
    {
        unsigned char b1, b2, b3;
        unsigned char lo = 0x80;
        unsigned char hi = 0xBF;

        if (remaining < 4)
            return MUK_RESULT_INVALID_ARGUMENT;

        if (b0 == 0xF0)
            lo = 0x90;
        else if (b0 == 0xF4)
            hi = 0x8F;

        b1 = v.data[i + 1];
        b2 = v.data[i + 2];
        b3 = v.data[i + 3];
        if (b1 < lo || b1 > hi || !MUK_UTF8_IS_CONT(b2) || !MUK_UTF8_IS_CONT(b3))
            return MUK_RESULT_INVALID_ARGUMENT;

        *codepoint = ((unsigned long)(b0 & 0x07) << 18)
                   | ((unsigned long)(b1 & 0x3F) << 12)
                   | ((unsigned long)(b2 & 0x3F) << 6)
                   |  (unsigned long)(b3 & 0x3F);

        *offset = i + 4;
        return MUK_RESULT_SUCCESS;
    }

    return MUK_RESULT_INVALID_ARGUMENT;
}

muk_bool muk_utf8_validate(muk_view v, size_t* error_offset)
{
    size_t offset = 0;
    unsigned long cp;

    while (offset < v.size)
    {
        if (muk_utf8_decode(v, &offset, &cp) != MUK_RESULT_SUCCESS)
        {
            if (error_offset)
                *error_offset = offset;
            return muk_false;
        }
    }
    return muk_true;
}

muk_result muk_utf8_length(muk_view v, size_t* out)
{
    size_t offset = 0;
    size_t count = 0;
    unsigned long cp;

    while (offset < v.size)
    {
        if (muk_utf8_decode(v, &offset, &cp) != MUK_RESULT_SUCCESS)
            return MUK_RESULT_INVALID_ARGUMENT;

        ++count;
    }

    *out = count;
    return MUK_RESULT_SUCCESS;
}

muk_result muk_str_push_codepoint(muk_str* s, const muk_allocator* a, unsigned long cp)
{
    unsigned char tmp[MUK_UTF8_MAX_LENGTH];
    size_t n;
    muk_result r = muk_utf8_encode(cp, tmp, &n);

    if (r != MUK_RESULT_SUCCESS)
        return r;

    return muk_str_push(s, a, muk_view_new(tmp, n));
}