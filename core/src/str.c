#include <muk/str.h>

#include <limits.h>



size_t muk_cstr_length(const char* cstr)
{
    const char* p = cstr;

    if (cstr == NULL)
        return 0;

    while (*p != '\0')
        ++p;

    return (size_t)(p - cstr);
}

muk_view muk_view_from_cstr(const char* cstr)
{
    return muk_view_new(cstr, muk_cstr_length(cstr));
}


muk_bool muk_str_equals(muk_view a, muk_view b)
{
    return a.size == b.size && muk_memory_compare(a.data, b.data, a.size) == 0;
}

muk_bool muk_str_equals_nocase(muk_view a, muk_view b)
{
    size_t i;

    if (a.size != b.size)
        return muk_false;

    for (i = 0; i < a.size; ++i)
    {
        if (muk_ascii_to_lower(a.data[i]) != muk_ascii_to_lower(b.data[i]))
            return muk_false;
    }
    return muk_true;
}

int muk_str_compare(muk_view a, muk_view b)
{
    size_t common = a.size < b.size ? a.size : b.size;
    int r = muk_memory_compare(a.data, b.data, common);

    if (r != 0)
        return r;

    if (a.size == b.size)
        return 0;
    return a.size < b.size ? -1 : 1;
}

muk_bool muk_str_starts_with(muk_view v, muk_view prefix)
{
    return prefix.size <= v.size && muk_memory_compare(v.data, prefix.data, prefix.size) == 0;
}

muk_bool muk_str_ends_with(muk_view v, muk_view suffix)
{
    if (suffix.size > v.size)
        return muk_false;

    if (suffix.size == 0)
        return muk_true;

    return muk_memory_compare(v.data + (v.size - suffix.size), suffix.data, suffix.size) == 0;
}



muk_bool muk_str_find_byte(muk_view v, unsigned char byte, size_t* out)
{
    size_t i;

    for (i = 0; i < v.size; ++i)
    {
        if (v.data[i] == byte)
        {
            if (out)
                *out = i;
            return muk_true;
        }
    }
    return muk_false;
}

static muk_bool muk_str_match_at(muk_view v, muk_view needle, size_t index)
{
    return v.data[index] == needle.data[0]
        && muk_memory_compare(v.data + index + 1, needle.data + 1, needle.size - 1) == 0;
}

muk_bool muk_str_find(muk_view v, muk_view needle, size_t* out)
{
    size_t i, last;

    if (needle.size == 0)
    {
        if (out)
            *out = 0;
        return muk_true;
    }

    if (needle.size > v.size)
        return muk_false;

    last = v.size - needle.size;
    for (i = 0; i <= last; ++i)
    {
        if (muk_str_match_at(v, needle, i))
        {
            if (out)
                *out = i;
            return muk_true;
        }
    }
    return muk_false;
}

muk_bool muk_str_rfind(muk_view v, muk_view needle, size_t* out)
{
    size_t i;

    if (needle.size == 0)
    {
        if (out)
            *out = v.size;

        return muk_true;
    }

    if (needle.size > v.size)
        return muk_false;

    for (i = v.size - needle.size + 1; i-- > 0;)
    {
        if (muk_str_match_at(v, needle, i))
        {
            if (out)
                *out = i;

            return muk_true;
        }
    }
    return muk_false;
}

muk_bool muk_str_contains(muk_view v, muk_view needle)
{
    return muk_str_find(v, needle, NULL);
}

size_t muk_str_count(muk_view v, muk_view needle)
{
    size_t count = 0;
    size_t index;

    if (needle.size == 0)
        return 0;

    while (muk_str_find(v, needle, &index))
    {
        ++count;
        v = muk_view_new(v.data + index + needle.size, v.size - index - needle.size);
    }
    return count;
}


muk_view muk_str_trim_left(muk_view v)
{
    size_t i = 0;

    while (i < v.size && muk_ascii_is_space(v.data[i]))
        ++i;

    return i == 0 ? v : muk_view_new(v.data + i, v.size - i);
}

muk_view muk_str_trim_right(muk_view v)
{
    size_t n = v.size;

    while (n > 0 && muk_ascii_is_space(v.data[n - 1]))
        --n;

    return muk_view_new(v.data, n);
}

muk_view muk_str_trim(muk_view v)
{
    return muk_str_trim_right(muk_str_trim_left(v));
}

muk_bool muk_str_strip_prefix(muk_view v, muk_view prefix, muk_view* out)
{
    if (!muk_str_starts_with(v, prefix))
        return muk_false;

    *out = prefix.size == 0 ? v : muk_view_new(v.data + prefix.size, v.size - prefix.size);
    return muk_true;
}

muk_bool muk_str_strip_suffix(muk_view v, muk_view suffix, muk_view* out)
{
    if (!muk_str_ends_with(v, suffix))
        return muk_false;

    *out = muk_view_new(v.data, v.size - suffix.size);
    return muk_true;
}


unsigned long muk_str_hash(muk_view v)
{
    unsigned long h = 0x811C9DC5UL;
    size_t i;

    for (i = 0; i < v.size; ++i)
    {
        h ^= (unsigned long)v.data[i];
        h = (h * 0x01000193UL) & 0xFFFFFFFFUL;
    }
    return h;
}

void muk_str_to_lower(muk_span s)
{
    size_t i;

    for (i = 0; i < s.size; ++i)
        s.data[i] = muk_ascii_to_lower(s.data[i]);
}

void muk_str_to_upper(muk_span s)
{
    size_t i;

    for (i = 0; i < s.size; ++i)
        s.data[i] = muk_ascii_to_upper(s.data[i]);
}


muk_str_split_iterator muk_str_split_new(muk_view v, muk_view delimiter)
{
    muk_str_split_iterator it;
    it.rest = v;
    it.delimiter = delimiter;
    it.done = muk_false;
    return it;
}

muk_bool muk_str_split_next(muk_str_split_iterator* it, muk_view* out)
{
    size_t index;

    if (it->done)
        return muk_false;

    if (it->delimiter.size > 0 && muk_str_find(it->rest, it->delimiter, &index))
    {
        *out = muk_view_new(it->rest.data, index);
        it->rest = muk_view_new(
            it->rest.data + index + it->delimiter.size, it->rest.size - index - it->delimiter.size);
    }
    else
    {
        *out = it->rest;
        it->done = muk_true;
    }
    return muk_true;
}

static muk_result muk_str_parse_magnitude(muk_view v, unsigned base, unsigned long* out)
{
    unsigned long acc = 0;
    unsigned long ub = (unsigned long)base;
    int overflow = 0;
    size_t i;
    int digit;

    if (base < 2 || base > 36 || v.size == 0)
        return MUK_RESULT_INVALID_ARGUMENT;

    for (i = 0; i < v.size; ++i)
    {
        digit = muk_ascii_digit_value(v.data[i], base);
        if (digit < 0)
            return MUK_RESULT_INVALID_ARGUMENT;

        if (!overflow)
        {
            if (acc > (ULONG_MAX - (unsigned long)digit) / ub)
                overflow = 1;
            else
                acc = acc * ub + (unsigned long)digit;
        }
    }

    if (overflow)
        return MUK_RESULT_OVERFLOW;

    *out = acc;
    return MUK_RESULT_SUCCESS;
}

muk_result muk_str_parse_ulong(muk_view v, unsigned base, unsigned long* out)
{
    return muk_str_parse_magnitude(v, base, out);
}

muk_result muk_str_parse_long(muk_view v, unsigned base, long* out)
{
    int negative = 0;
    unsigned long magnitude;
    muk_result r;

    if (v.size > 0 && (v.data[0] == 0x2D || v.data[0] == 0x2B))
    {
        negative = v.data[0] == 0x2D;
        v = muk_view_new(v.data + 1, v.size - 1);
    }

    r = muk_str_parse_magnitude(v, base, &magnitude);
    if (r != MUK_RESULT_SUCCESS)
        return r;

    if (negative)
    {
        if (magnitude > (unsigned long)LONG_MAX + 1UL)
            return MUK_RESULT_OVERFLOW;

        *out = magnitude == 0 ? 0 : -(long)(magnitude - 1UL) - 1;
    }
    else
    {
        if (magnitude > (unsigned long)LONG_MAX)
            return MUK_RESULT_OVERFLOW;

        *out = (long)magnitude;
    }
    return MUK_RESULT_SUCCESS;
}


muk_result muk_str_push_cstr(muk_str* s, const muk_allocator* a, const char* cstr)
{
    return muk_str_push(s, a, muk_view_from_cstr(cstr));
}

muk_result muk_str_push_char(muk_str* s, const muk_allocator* a, char c)
{
    return muk_str_push(s, a, muk_view_new(&c, 1));
}

muk_result muk_str_push_repeat(muk_str* s, const muk_allocator* a, char c, size_t count)
{
    return muk_buf_push_fill(s, a, MUK_STR_ALIGNMENT, (unsigned char)c, count);
}

static muk_result muk_str_push_number(
    muk_str* s, const muk_allocator* a, unsigned long magnitude, int negative, unsigned base)
{
    unsigned char tmp[sizeof(unsigned long) * CHAR_BIT + 1];
    size_t pos = sizeof tmp;
    unsigned long ub = (unsigned long)base;

    if (base < 2 || base > 36)
        return MUK_RESULT_INVALID_ARGUMENT;

    do
    {
        tmp[--pos] = muk_ascii_digit_char((unsigned)(magnitude % ub));
        magnitude /= ub;
    }
    while (magnitude != 0);

    if (negative)
        tmp[--pos] = 0x2D;

    return muk_str_push(s, a, muk_view_new(tmp + pos, sizeof tmp - pos));
}

muk_result muk_str_push_ulong(muk_str* s, const muk_allocator* a, unsigned long value, unsigned base)
{
    return muk_str_push_number(s, a, value, 0, base);
}

muk_result muk_str_push_long(muk_str* s, const muk_allocator* a, long value, unsigned base)
{
    unsigned long magnitude = value < 0 ? 0UL - (unsigned long)value : (unsigned long)value;

    return muk_str_push_number(s, a, magnitude, value < 0, base);
}



muk_result muk_str_cstr(muk_str* s, const muk_allocator* a, const char** out)
{
    muk_result r = muk_buf_ensure_unused_capacity(s, a, MUK_STR_ALIGNMENT, 1);
    if (r != MUK_RESULT_SUCCESS)
        return r;

    s->data[s->size] = 0;
    *out = (const char*)s->data;
    return MUK_RESULT_SUCCESS;
}