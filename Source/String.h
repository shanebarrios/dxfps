#pragma once

#include "Common.h"

template <typename CharT> static constexpr usize StrLen(const CharT* str)
{
    usize len = 0;
    for (; str[len] != '\0'; len++)
        ;
    return len;
}
