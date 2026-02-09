#pragma once

#include "Common.h"

struct TrueType
{
    static constexpr bool Value = true;
    using Type = TrueType;
    constexpr operator bool() const { return true; }
    constexpr bool operator()() const { return true; }
};

struct FalseType
{
    static constexpr bool Value = false;
    using Type = FalseType;
    constexpr operator bool() const { return false; }
    constexpr bool operator()() const { return false; }
};

template <typename T>
struct RemoveReference
{
    using Type = T;
};

template <typename T>
struct RemoveReference<T&>
{
    using Type = T;
};

template <typename T>
struct RemoveReference<T&&>
{
    using Type = T;
};

template <typename T>
struct IsEmpty
{
    // TODO: this might be MSVC specific
    static constexpr bool Value = __is_empty(T);
};

template <typename T>
constexpr RemoveReference<T>::Type Move(T&& t)
{
    return static_cast<RemoveReference<T>::Type&&>(t);
}

template <typename T>
constexpr T&& Forward(typename RemoveReference<T>::Type&& t)
{
    return static_cast<T&&>(t);
}

template <typename T>
struct Pair
{
    T first;
    T second;
};
