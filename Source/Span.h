#pragma once

#include "Array.h"
#include "Common.h"
#include "Utility.h"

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
    explicit constexpr Span(T* data, usize size)
        requires IsDynamic
        : mData{data}, mSize{size}
    {
    }

    template <typename Range>
        requires requires(Range r) {
            r.Data();
            r.Size();
        }
    explicit constexpr Span(Range&& range)
        requires IsDynamic
        : mData{range.Data()}, mSize{range.Size()}
    {
    }

    explicit constexpr Span(const Array<ValueType, N>& arr)
        requires(!IsDynamic && Const)
        : mData{arr.Data()}
    {
    }

    explicit constexpr Span(Array<ValueType, N>& arr)
        requires(!IsDynamic && !Const)
        : mData{arr.Data()}
    {
    }

    explicit constexpr Span(T (&arr)[N])
        requires(!IsDynamic)
        : mData{arr}
    {
    }

    template <usize M>
    explicit constexpr Span(T (&arr)[M])
        requires(IsDynamic)
        : mData{arr}, mSize{M}
    {
    }

    constexpr Span& operator=(const Span& span)
    {
        mData = span.mData;
        if constexpr (IsDynamic)
            mSize = span.mSize;
        return *this;
    }

    template <typename Range>
        requires requires(Range r) {
            r.Data();
            r.Size();
        }
    constexpr Span& operator=(Range&& range)
        requires IsDynamic
    {
        mData = range.Data();
        mSize = range.Size();
        return *this;
    }

    constexpr Span& operator=(const Array<ValueType, N>& arr)
        requires(!IsDynamic && Const)
    {
        mData = arr.Data();
        return *this;
    }

    constexpr Span& operator=(T (&arr)[N])
        requires(!IsDynamic)
    {
        mData = arr;
        return *this;
    }

    template <usize M>
    constexpr Span& operator=(T (&arr)[M])
        requires(IsDynamic)
    {
        mData = arr;
        mSize = M;
        return *this;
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
