#pragma once

#include "Core/Common.h"

template <typename It, typename T>
constexpr It Find(It begin, It end, const T& val)
{
    for (; begin != end; begin++)
    {
        if (*begin == val)
            return begin;
    }
    return end;
}

template <typename It, typename T, typename F>
constexpr It FindIf(It begin, It end, F&& pred)
{
    for (; begin != end; begin++)
    {
        if (pred(*begin))
            return begin;
    }
    return end;
}
