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
constexpr T Accumulate(It begin, It end, T init, F f)
{
    T total = init;
    for (; begin != end; begin++)
    {
        total += T(f(*begin));
    }
    return total;
}

template <typename T> struct Less
{
    constexpr bool operator()(const T& t1, const T& t2) const
    {
        return t1 < t2;
    }
};

template <typename T> struct Greater
{
    constexpr bool operator()(const T& t1, const T& t2) const
    {
        return t1 > t2;
    }
};

template <typename It,
          typename Compare = Less<typename IteratorTraits<It>::ValueType>>
constexpr void InsertionSort(It begin, It end, Compare comp = {})
{
    for (It i = begin + 1; i < end; i++)
    {
        const auto key = *i;
        It j = i - 1;
        for (; j >= begin && comp(key, *j); j--)
        {
            *(j + 1) = *j;
        }
        *(j + 1) = key;
    }
}
