#pragma once

#include "Core/Common.h"
#include "Lib/Utility.h"

inline constexpr usize DynamicSize = SIZE_MAX;
template <typename T, size_t N = DynamicSize> class Span
{
  public:
    static constexpr bool IsDynamic = N == DynamicSize;
    static constexpr bool Const = IsConst<T>::Value;
    using ValueType = RemoveConst<T>::Type;

    constexpr Span()
        requires(IsDynamic || N == 0)
        : mData{nullptr}, mSize{}
    {
    }
    constexpr Span(T* data, usize size)
        requires IsDynamic
        : mData{data}, mSize{size}
    {
    }

    template <typename Range>
        requires requires(Range r) {
            r.Data();
            r.Size();
        }
    constexpr Span(Range&& range)
        requires IsDynamic
        : mData{range.Data()}, mSize{range.Size()}
    {
    }

    template <usize M>
    constexpr Span(T (&arr)[M])
        requires IsDynamic
        : mData{arr}, mSize{M}
    {
    }

    template <usize M>
    constexpr Span(T (&arr)[M])
        requires(N == M && !IsDynamic)
        : mData{arr}
    {
    }

    constexpr usize Size() const
    {
        if constexpr (IsDynamic)
            return mSize;
        else
            return N;
    };

    constexpr const T& operator[](usize i) const { return mData[i]; }
    constexpr T& operator[](usize i)
        requires(!Const)
    {
        return mData[i];
    }

    constexpr const T* Data() const { return mData; }
    constexpr T* Data()
        requires(!Const)
    {
        return mData;
    }

    constexpr T* begin() const { return mData; }
    constexpr T* end() const
    {
        if constexpr (IsDynamic)
            return mData + mSize;
        else
            return mData + N;
    }

  private:
    struct EmptyStruct
    {
    };

    T* mData;
#ifdef _MSC_VER
    [[msvc::no_unique_address]] Conditional<IsDynamic, usize, EmptyStruct>::Type
#else
    [[no_unique_address]] Conditional<IsDynamic, usize, EmptyStruct>::Type
#endif
        mSize;
};
