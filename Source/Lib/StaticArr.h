#pragma once

#include "Lib/Types.h"
#include "Lib/Utility.h"

template <typename T, usize N> class StaticArr
{
  public:
    constexpr StaticArr() : mSize{0} {}

    StaticArr(const StaticArr& other) : mSize{other.mSize}
    {
        for (usize i = 0; i < mSize; i++)
            new (Data() + i) T(other.At(i));
    }

    StaticArr(StaticArr&& other) : mSize{other.mSize}
    {
        for (usize i = 0; i < mSize; i++)
            new (Data() + i) T(Move(other.At(i)));
        other.Clear();
    }

    ~StaticArr() { Clear(); }

    StaticArr& operator=(const StaticArr& other) = delete;
    StaticArr& operator=(StaticArr&& other) = delete;

    constexpr void Append(const T& val) { new (Data() + (mSize++)) T(val); }

    template <typename... Args> constexpr void Emplace(Args&&... args)
    {
        new (Data() + (mSize++)) T(Forward<Args>(args)...);
    }

    constexpr void Clear()
    {
        for (usize i = 0; i < mSize; i++)
            At(i).~T();
        mSize = 0;
    }

    constexpr usize Size() const { return mSize; }
    constexpr usize Capacity() const { return N; }
    constexpr bool32 Empty() const { return mSize == 0; }

    constexpr T* Data() { return reinterpret_cast<T*>(mData); }
    constexpr const T* Data() const
    {
        return reinterpret_cast<const T*>(mData);
    }

    constexpr T& Front() { return At(0); }
    constexpr const T& Front() const { return At(0); }
    constexpr T& Back() { return At(mSize - 1); }
    constexpr const T& Back() const { return At(mSize - 1); }

    constexpr T& operator[](usize i) { return At(i); }
    constexpr const T& operator[](usize i) const { return At(i); }

    T* begin() { return Data(); }
    T* end() { return Data() + mSize; }
    const T* begin() const { return Data(); }
    const T* end() const { return Data() + mSize; }

  private:
    T& At(usize index) { return Data()[index]; }

    const T& At(usize index) const { return Data()[index]; }

  private:
    alignas(T) u8 mData[sizeof(T) * N];
    usize mSize = 0;
};
