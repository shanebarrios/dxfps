#pragma once

#include "Core/Common.h"

template <typename T, usize N> class StaticArr
{
  public:
    constexpr void Append(const T& val) { mData[mSize++] = val; }

    // NOTE: This does not call destructors right now
    constexpr void Reset() { mSize = 0; }

    constexpr usize Size() const { return mSize; }
    constexpr usize Capacity() const { return N; }
    constexpr bool32 Empty() const { return mSize == 0; }

    constexpr T* Data() { return mData; }
    constexpr const T* Data() const { return mData; }

    constexpr T& Front() { return mData[0]; }
    constexpr const T& Front() const { return mData[0]; }
    constexpr T& Back() { return mData[mSize - 1]; }
    constexpr const T& Back() const { return mData[mSize - 1]; }

    constexpr T& operator[](usize i) { return mData[i]; }
    constexpr const T& operator[](usize i) const { return mData[i]; }

    T* begin() { return mData; }
    T* end() { return mData + mSize; }
    const T* begin() const { return mData; }
    const T* end() const { return mData + mSize; }

  private:
    T mData[N]{};
    usize mSize = 0;
};
