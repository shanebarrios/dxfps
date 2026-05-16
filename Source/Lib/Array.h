#pragma once

#include "Lib/Types.h"

template <typename T, usize N> class Array
{
  public:
    static_assert(N > 0);

    T mData[N];

    constexpr usize Size() const { return N; }

    constexpr T& operator[](usize i) { return mData[i]; }
    constexpr const T& operator[](usize i) const { return mData[i]; }

    constexpr T& Front() { return mData[0]; }
    constexpr const T& Front() const { return mData[0]; }

    constexpr T& Back() { return mData[N - 1]; }
    constexpr const T& Back() const { return mData[N - 1]; }

    constexpr T* Data() { return mData; }
    constexpr const T* Data() const { return mData; }

    constexpr T* begin() { return mData; }
    constexpr const T* begin() const { return mData; }

    constexpr T* end() { return mData + N; }
    constexpr const T* end() const { return mData + N; }
};
