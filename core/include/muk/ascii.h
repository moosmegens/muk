#ifndef MUK_ASCII_H
#define MUK_ASCII_H

#include <muk/bool.h>
#include <muk/compiler.h>



MUK_INLINE muk_bool muk_ascii_is_digit(unsigned char c) { return c >= 0x30 && c <= 0x39; }
MUK_INLINE muk_bool muk_ascii_is_upper(unsigned char c) { return c >= 0x41 && c <= 0x5A; }
MUK_INLINE muk_bool muk_ascii_is_lower(unsigned char c) { return c >= 0x61 && c <= 0x7A; }

MUK_INLINE muk_bool muk_ascii_is_alpha(unsigned char c)
{
    return muk_ascii_is_upper(c) || muk_ascii_is_lower(c);
}

MUK_INLINE muk_bool muk_ascii_is_alnum(unsigned char c)
{
    return muk_ascii_is_alpha(c) || muk_ascii_is_digit(c);
}

MUK_INLINE muk_bool muk_ascii_is_space(unsigned char c)
{
    return c == 0x20 || (c >= 0x09 && c <= 0x0D);
}

MUK_INLINE unsigned char muk_ascii_to_lower(unsigned char c)
{
    return muk_ascii_is_upper(c) ? (unsigned char)(c + 0x20) : c;
}

MUK_INLINE unsigned char muk_ascii_to_upper(unsigned char c)
{
    return muk_ascii_is_lower(c) ? (unsigned char)(c - 0x20) : c;
}

MUK_INLINE int muk_ascii_digit_value(unsigned char c, unsigned base)
{
    unsigned v;

    if (c >= 0x30 && c <= 0x39)
        v = (unsigned)(c - 0x30);
    else if (c >= 0x61 && c <= 0x7A)
        v = (unsigned)(c - 0x61) + 10u;
    else if (c >= 0x41 && c <= 0x5A)
        v = (unsigned)(c - 0x41) + 10u;
    else
        return -1;

    return v < base ? (int)v : -1;
}

MUK_INLINE unsigned char muk_ascii_digit_char(unsigned value)
{
    return value < 10u ? (unsigned char)(0x30u + value) : (unsigned char)(0x61u + value - 10u);
}

#endif /* MUK_ASCII_H */