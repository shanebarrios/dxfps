#pragma once

#include "Lib/DynArray.h"
#include "Lib/Types.h"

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

template <typename It, typename Pred>
constexpr It FindIf(It begin, It end, Pred pred)
{
    for (; begin != end; begin++)
    {
        if (pred(*begin))
            return begin;
    }
    return end;
}

template <typename It, typename Pred>
constexpr It RemoveIf(It begin, It end, Pred pred)
{
    begin = FindIf(begin, end, pred);
    if (begin == end)
        return end;

    for (It cur = begin; cur != end; cur++)
    {
        if (!pred(*cur))
            *begin++ = Move(*cur);
    }

    return begin;
}

template <typename T, typename Predicate>
usize EraseIf(DynArray<T>& arr, Predicate pred)
{
    auto it = RemoveIf(arr.begin(), arr.end(), pred);
    const usize ret = arr.end() - it;
    arr.Erase(it, arr.end());
    return ret;
}

template <typename T> void Swap(T& a, T& b)
{
    T tmp = Move(a);
    a = Move(b);
    b = Move(tmp);
}

template <typename It, typename T, typename F>
constexpr T Accumulate(It begin, It end, F f)
{
    T total{};
    for (; begin != end; begin++)
    {
        total += f(*begin);
    }
    return total;
}
