#ifndef MUK_UTF8_H
#define MUK_UTF8_H

#include <muk/bool.h>
#include <muk/result.h>
#include <muk/span.h>
#include <muk/str.h>

#include <stddef.h>



#define MUK_UTF8_MAX_LENGTH 4


size_t muk_utf8_encoded_length(unsigned long cp);

muk_result muk_utf8_encode(unsigned long cp, unsigned char out[MUK_UTF8_MAX_LENGTH], size_t* length);

muk_result muk_utf8_decode(muk_view v, size_t* offset, unsigned long* codepoint);

muk_bool muk_utf8_validate(muk_view v, size_t* error_offset);

muk_result muk_utf8_length(muk_view v, size_t* out);

muk_result muk_str_push_codepoint(muk_str* s, const muk_allocator* a, unsigned long cp);



#endif /* MUK_UTF8_H */