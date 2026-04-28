#pragma once

#include "Core/Common.h"
#include "Lib/ScalarMath.h"
template <typename CharT> inline constexpr usize StrLen(const CharT* str)
{
    usize len = 0;
    for (; str[len] != '\0'; len++)
        ;
    return len;
}

template <typename T> class BasicStringView
{
  public:
    static constexpr usize Npos = static_cast<usize>(-1);

    constexpr BasicStringView() : mPtr{nullptr}, mSize{0} {}

    constexpr BasicStringView(const T* str) : mPtr{str}, mSize{StrLen(str)} {}

    constexpr BasicStringView(const T* str, usize len) : mPtr{str}, mSize{len}
    {
    }

    constexpr const T* Data() const { return mPtr; }
    constexpr usize Size() const { return mSize; }

    constexpr BasicStringView Substr(usize pos = 0, usize count = Npos) const
    {
        if (pos > mSize)
            pos = mSize;
        return BasicStringView{mPtr + pos, Math::Min(count, mSize - pos)};
    }

    constexpr BasicStringView& RemovePrefix(usize count)
    {
        mPtr += count;
        mSize -= count;
        return *this;
    }

    constexpr bool Empty() const { return mSize == 0; }

    constexpr usize Find(T c, usize pos = 0) const
    {
        for (; pos < mSize; pos++)
            if (mPtr[pos] == c)
                return pos;
        return Npos;
    }

    constexpr usize Find(BasicStringView str, usize pos = 0) const
    {
        if (str.Empty())
            return pos < mSize ? pos : Npos;
        if (str.Size() > mSize)
            return Npos;
        for (; pos <= mSize - str.Size(); pos++)
        {
            const BasicStringView substr = Substr(pos, str.Size());
            if (substr == str)
                return pos;
        }
        return Npos;
    }

    constexpr usize FindLastOf(T c, usize pos = Npos) const
    {
        const usize end = Math::Min(pos, mSize - 1);
        for (usize i = end; i-- > 0;)
            if (mPtr[i] == c)
                return i;
        return Npos;
    }

    constexpr const T& operator[](usize i) const { return mPtr[i]; }

    constexpr bool operator==(BasicStringView other) const
    {
        if (mSize != other.mSize)
            return false;
        for (usize i = 0; i < mSize; i++)
            if (mPtr[i] != other.mPtr[i])
                return false;
        return true;
    }

    constexpr bool operator!=(BasicStringView other) const
    {
        return !(*this == other);
    }

    constexpr const T* begin() const { return mPtr; }
    constexpr const T* end() const { return mPtr + mSize; }

  private:
    const T* mPtr;
    usize mSize;
};

using StringView = BasicStringView<char>;

using StringID = u64;

constexpr StringID ToStringID(StringView str)
{
    constexpr u64 fnvOffsetBasis = 14695981039346656037ull;
    constexpr u64 fnvPrime = 1099511628211ull;

    u64 hash = fnvOffsetBasis;

    for (usize i = 0; i < str.Size(); i++)
    {
        hash = hash ^ static_cast<u8>(str[i]);
        hash = hash * fnvPrime;
    }
    return hash;
}

constexpr StringID operator""_sid(const char* str, usize)
{
    return ToStringID(str);
}

constexpr bool32 IsDigit(char c)
{
    return c >= '0' && c <= '9';
}

template <typename T> constexpr T StrConv(StringView str) = delete;

template <> constexpr float StrConv(StringView str)
{
    u64 intPart = 0;
    u64 fracPart = 0;
    u64 fracDivide = 1;

    usize i = 0;
    float sign = 1.0f;

    for (; i < str.Size() && str[i] == ' '; i++)
        ;

    if (i < str.Size() && (str[i] == '-' || str[i] == '+'))
    {
        if (str[i] == '-')
            sign = -1.0f;
        i++;
    }

    for (; i < str.Size() && IsDigit(str[i]); i++)
    {
        intPart = intPart * 10 + (str[i] - '0');
    }

    if (i < str.Size() && str[i] == '.')
    {
        i++;
        for (; i < str.Size() && IsDigit(str[i]); i++)
        {
            fracPart = fracPart * 10 + (str[i] - '0');
            fracDivide *= 10;
        }
    }
    return sign *
           (static_cast<float>(intPart) +
            static_cast<float>(fracPart) / static_cast<float>(fracDivide));
}

template <> constexpr int StrConv(StringView str)
{
    int num = 0;
    int sign = 1;
    usize i = 0;

    for (; i < str.Size() && str[i] == ' '; i++)
        ;

    if (i < str.Size() && (str[i] == '-' || str[i] == '+'))
    {
        if (str[i] == '-')
            sign = -1;
        i++;
    }

    for (; i < str.Size() && IsDigit(str[i]); i++)
    {
        num = num * 10 + (str[i] - '0');
    }

    return num * sign;
}
