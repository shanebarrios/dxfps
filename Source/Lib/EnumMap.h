#pragma once

#include "Lib/Array.h"
#include "Lib/Types.h"
#include "Lib/Utility.h"

template <typename E, typename T, usize N = static_cast<usize>(E::Count)>
class EnumMap
{
  public:
    static_assert(N > 0);

    constexpr usize Size() const { return N; }

    constexpr T& operator[](E key) { return mData[static_cast<usize>(key)]; }

    constexpr const T& operator[](E key) const
    {
        return mData[static_cast<usize>(key)];
    }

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

  private:
    Array<T, N> mData;
};

template <typename E> class EnumRange;

template <typename E>
    requires IsEnumV<E> && requires { E::Count; }
class EnumIterator
{
  public:
    constexpr E operator*() const { return mValue; }

    constexpr EnumIterator& operator++()
    {
        mValue = static_cast<E>(ToUnderlying(mValue) + 1);
        return *this;
    }

    constexpr bool operator==(const EnumIterator& other) const
    {
        return mValue == other.mValue;
    }

    constexpr bool operator!=(const EnumIterator& other) const
    {
        return mValue != other.mValue;
    }

    friend class EnumRange<E>;

  private:
    constexpr EnumIterator(E value) : mValue{value} {}

  private:
    E mValue;
};

template <typename E> class EnumRange
{
  public:
    constexpr EnumRange() {}

    constexpr EnumIterator<E> begin() const
    {
        return EnumIterator{static_cast<E>(0)};
    }

    constexpr EnumIterator<E> end() const { return EnumIterator{E::Count}; }

  private:
};
