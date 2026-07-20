#pragma once

#include "Lib/Algorithm.h"
#include "Lib/ScalarMath.h"
#include "Lib/Types.h"
#include "Lib/Utility.h"

#pragma intrinsic(memcpy, memset, memcmp)

extern "C"
{
    void* memcpy(void* dst, const void* src, usize n);
    void* memset(void* dst, int val, usize n);
    int memcmp(const void* s1, const void* s2, usize n);
    int strcmp(const char* s1, const char* s2);
}

template <typename CharT> constexpr usize StrLen(const CharT* str)
{
    usize len = 0;
    for (; str[len] != '\0'; len++)
        ;
    return len;
}

template <typename CharT> class BasicStringView;

template <typename CharT, typename Alloc = Allocator<CharT>> class BasicString
{
  public:
    using SizeType = u32;
    static constexpr SizeType AllocGran = 32;
    static constexpr SizeType BaseSize = 16;

    BasicString() : BasicString{Alloc{}} {}

    explicit BasicString(const Alloc& alloc)
        : mSize{0}, mCapacity{BaseSize}, mPtr{mBase}, mAlloc{alloc}
    {
    }

    BasicString(const CharT* cstr, const Alloc& alloc = Alloc{})
        : BasicString{cstr, static_cast<SizeType>(StrLen(cstr)), alloc}
    {
    }

    BasicString(const CharT* cstr, SizeType len, const Alloc& alloc = Alloc{})
        : mAlloc{alloc}
    {
        EnsureAlloced(len + 1, false);
        mSize = len;
        CopyRange(mPtr, cstr, len);
        mPtr[len] = '\0';
    }

    BasicString(u32 count, CharT c = CharT{}, const Alloc& alloc = Alloc{})
        : mAlloc{alloc}
    {
        EnsureAlloced(count + 1, false);
        mSize = count;
        for (usize i = 0; i < count; i++)
            mPtr[i] = c;
        mPtr[count] = '\0';
    }

    BasicString(BasicString&& other)
        : mSize{other.mSize}, mCapacity{other.mCapacity},
          mAlloc{Move(other.mAlloc)}
    {
        if (other.mPtr != other.mBase)
        {
            mPtr = other.mPtr;
            other.mPtr = nullptr;
            other.mCapacity = 0;
            other.mSize = 0;
        }
        else
        {
            CopyRange(mPtr, other.mPtr, other.mSize + 1);
        }
    }

    BasicString(const BasicString& other)
        : mSize{other.mSize}, mCapacity{other.mCapacity}, mAlloc{other.mAlloc}
    {
        if (mCapacity > BaseSize)
        {
            mPtr = mAlloc.Allocate(mCapacity);
        }
        CopyRange(mPtr, other.mPtr, other.mSize + 1);
    }

    BasicString(const BasicStringView<CharT>& sv);

    ~BasicString()
    {
        if (mPtr != mBase)
            mAlloc.Deallocate(mPtr, mCapacity);
    }

    BasicString& operator=(const BasicString& other)
    {
        if (&other == this)
            return *this;

        EnsureAlloced(other.mSize + 1, false);
        CopyRange(mPtr, other.mPtr, other.mSize + 1);
        mSize = other.mSize;
        mAlloc = other.mAlloc;

        return *this;
    }

    BasicString& operator=(BasicString&& other)
    {
        if (&other == this)
            return *this;

        mSize = other.mSize;
        mCapacity = other.mCapacity;

        if (mPtr != mBase)
        {
            mAlloc.Deallocate(mPtr, mCapacity);
            mPtr = mBase;
        }

        if (other.mPtr != other.mBase)
        {
            mPtr = other.mPtr;
            other.mPtr = nullptr;
            other.mCapacity = 0;
            other.mSize = 0;
        }
        else
        {
            CopyRange(mPtr, other.mPtr, other.mSize + 1);
        }
        return *this;
    }

    BasicString& operator=(const CharT* cstr)
    {
        return (*this = BasicStringView<CharT>(cstr));
    }

    BasicString& operator=(const BasicStringView<CharT>& sv);

    SizeType Size() const { return mSize; }

    CharT& operator[](SizeType i) { return mPtr[i]; }
    const CharT& operator[](SizeType i) const { return mPtr[i]; }

    BasicString& Append(BasicStringView<CharT> str);
    BasicString& Append(const BasicString& str)
    {
        return Append(BasicStringView<CharT>{str});
    }

    BasicString& Append(CharT c)
    {
        EnsureAlloced(mSize + 2, true);
        mPtr[mSize++] = c;
        mPtr[mSize] = '\0';
        return *this;
    }

    BasicString& AppendPath(BasicStringView<CharT> str);

    BasicString& AppendExtension(BasicStringView<CharT> str);

    BasicString& ReplaceEvery(CharT match, CharT with)
    {
        for (SizeType i = 0; i < mSize; i++)
        {
            if (mPtr[i] == match)
            {
                mPtr[i] = with;
            }
        }
        return *this;
    }

    void Clear()
    {
        mSize = 0;
        mPtr[0] = '\0';
    }

    void Reserve(SizeType size) { EnsureAlloced(size, true); }

    BasicString& StripFileExtension()
    {
        for (u32 i = mSize; i-- > 0;)
        {
            if (mPtr[i] == '.')
            {
                mPtr[i] = '\0';
                mSize = i;
                return *this;
            }
        }
        mPtr[0] = '\0';
        mSize = 0;
        return *this;
    }

    BasicString& StripFileName()
    {
        bool isFile = false;
        for (u32 i = mSize; i-- > 0;)
        {
            if (mPtr[i] == '.')
                isFile = true;
            if (mPtr[i] == '/' || mPtr[i] == '\\')
            {
                if (isFile)
                {
                    mPtr[i] = '\0';
                    mSize = i;
                }
                return *this;
            }
        }
        mPtr[0] = '\0';
        mSize = 0;
        return *this;
    }

    BasicStringView<CharT> GetParentPath() const;

    BasicStringView<CharT> GetExtension() const;

    BasicStringView<CharT> GetFilename() const;

    BasicStringView<CharT> GetFilenameNoExtension() const;

    BasicString& operator+=(BasicStringView<CharT> other)
    {
        return Append(other);
    }

    bool operator==(const BasicString& other) const
    {
        if (mSize != other.mSize)
            return false;

        return memcmp(mPtr, other.mPtr, mSize) == 0;
    }

    bool operator!=(const BasicString& other) const
    {
        return !(*this == other);
    }

    bool operator==(const CharT* cstr) const
    {
        const usize len = StrLen(cstr);
        if (static_cast<u32>(len) != mSize)
            return false;
        return memcmp(mPtr, cstr, mSize) == 0;
    }

    bool operator!=(const CharT* cstr) const { return !(*this == cstr); }

    BasicString operator+(BasicStringView<CharT> other) const;

    BasicString operator+(const CharT* other) const
    {
        return (*this) + BasicStringView<CharT>{other};
    }

    friend BasicString operator+(const CharT* lhs, const BasicString& rhs)
    {
        return BasicString{lhs} + rhs;
    }

    CharT& Front() { return mPtr[0]; }
    const CharT& Front() const { return mPtr[0]; }
    CharT& Back() { return mPtr[mSize - 1]; }
    const CharT& Back() const { return mPtr[mSize - 1]; }

    const CharT* CStr() const { return mPtr; }
    const CharT* Data() const { return mPtr; }

    CharT* Data() { return mPtr; }

    CharT* begin() { return mPtr; }
    CharT* end() { return mPtr + mSize; }
    const CharT* begin() const { return mPtr; }
    const CharT* end() const { return mPtr + mSize; }

    bool Empty() const { return mSize == 0; }

    explicit operator bool() const { return mSize > 0; }
    bool operator!() const { return mSize == 0; }

  private:
    void EnsureAlloced(SizeType amount, bool keepOld)
    {
        if (amount > mCapacity)
        {
            Reallocate(amount, keepOld);
        }
    }

    void Reallocate(SizeType amount, bool keepOld)
    {
        const SizeType allocAmount = AlignUp(amount, AllocGran);
        CharT* newData = mAlloc.Allocate(allocAmount);
        if (keepOld)
        {
            CopyRange(newData, mPtr, mSize + 1);
        }
        if (mPtr != mBase)
            mAlloc.Deallocate(mPtr, mCapacity);
        mPtr = newData;
        mCapacity = static_cast<u32>(allocAmount);
    }

  private:
    SizeType mSize = 0;
    SizeType mCapacity = BaseSize;
    CharT mBase[BaseSize];
    CharT* mPtr = mBase;
    [[msvc::no_unique_address]] Alloc mAlloc;
};

using String = BasicString<char>;
using WString = BasicString<wchar_t>;

namespace Pmr
{
using String = BasicString<char, PolymorphicAllocator<char>>;
using WString = BasicString<wchar_t, PolymorphicAllocator<wchar_t>>;
} // namespace Pmr

template <typename CharT> class BasicStringView
{
  public:
    static constexpr usize Npos = static_cast<usize>(-1);

    constexpr BasicStringView() : mPtr{nullptr}, mSize{0} {}

    constexpr BasicStringView(const CharT* str) : mPtr{str}, mSize{StrLen(str)}
    {
    }

    constexpr BasicStringView(const CharT* str, usize len)
        : mPtr{str}, mSize{len}
    {
    }

    BasicStringView(const BasicString<CharT>& str)
        : mPtr{str.Data()}, mSize{str.Size()}
    {
    }

    constexpr const CharT* Data() const { return mPtr; }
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

    constexpr usize Find(CharT c, usize pos = 0) const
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

    constexpr usize FindLastOf(CharT c, usize pos = Npos) const
    {
        const usize end = Math::Min(pos, mSize - 1);
        for (usize i = end; i-- > 0;)
            if (mPtr[i] == c)
                return i;
        return Npos;
    }

    constexpr const CharT& operator[](usize i) const { return mPtr[i]; }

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

    explicit constexpr operator bool() const { return !Empty(); }
    constexpr bool operator!() const { return Empty(); }

    constexpr const CharT* begin() const { return mPtr; }
    constexpr const CharT* end() const { return mPtr + mSize; }

  private:
    const CharT* mPtr;
    usize mSize;
};

using StringView = BasicStringView<char>;

template <typename CharT, typename Alloc>
BasicString<CharT, Alloc>::BasicString(const BasicStringView<CharT>& sv)
    : BasicString{sv.Data(), static_cast<SizeType>(sv.Size())}
{
}
template <typename CharT, typename Alloc>
BasicString<CharT, Alloc>& BasicString<CharT, Alloc>::operator=(
    const BasicStringView<CharT>& sv)
{
    const auto len = static_cast<SizeType>(sv.Size());
    EnsureAlloced(len + 1, false);
    CopyRange(mPtr, sv.Data(), len);
    mPtr[len] = '\0';
    return *this;
}

template <typename CharT, typename Alloc>
BasicStringView<CharT> BasicString<CharT, Alloc>::GetParentPath() const
{
    for (usize i = mSize; i-- > 0;)
    {
        if (mPtr[i] == '/' || mPtr[i] == '\\')
            return i > 0 ? BasicStringView<CharT>{mPtr, i}
                         : BasicStringView<CharT>{mPtr, 1};
    }
    return {};
}

template <typename CharT, typename Alloc>
BasicStringView<CharT> BasicString<CharT, Alloc>::GetExtension() const
{
    for (usize i = mSize; i-- > 0;)
    {
        if (mPtr[i] == '.')
            return BasicStringView<CharT>{mPtr + i + 1, mSize - i - 1};
    }
    return {};
}
template <typename CharT, typename Alloc>
BasicStringView<CharT> BasicString<CharT, Alloc>::GetFilename() const
{
    bool isFile = false;
    for (usize i = mSize; i-- > 0;)
    {
        if (mPtr[i] == '.')
            isFile = true;
        if (mPtr[i] == '\\' || mPtr[i] == '/')
        {
            if (isFile)
                return BasicStringView<CharT>{mPtr + i + 1, mSize - i - 1};
            return {};
        }
    }

    return isFile ? BasicStringView<CharT>{*this} : "";
}

template <typename CharT, typename Alloc>
BasicStringView<CharT> BasicString<CharT, Alloc>::GetFilenameNoExtension() const
{
    BasicStringView<CharT> filename = GetFilename();
    for (usize i = filename.Size(); i-- > 0;)
    {
        if (filename[i] == '.')
            return filename.Substr(0, i);
    }
    return filename;
}

template <typename CharT, typename Alloc>
BasicString<CharT, Alloc>& BasicString<CharT, Alloc>::Append(
    BasicStringView<CharT> str)
{
    EnsureAlloced(mSize + static_cast<SizeType>(str.Size()) + 1, true);
    CopyRange(mPtr + mSize, str.Data(), str.Size());
    mSize += static_cast<SizeType>(str.Size());
    mPtr[mSize] = '\0';
    return *this;
}

template <typename CharT, typename Alloc>
BasicString<CharT, Alloc>& BasicString<CharT, Alloc>::AppendPath(
    BasicStringView<CharT> str)
{
    if (str && *this)
    {
        EnsureAlloced(mSize + static_cast<SizeType>(str.Size()) + 2, true);
        if (mPtr[mSize - 1] != '/')
        {
            mPtr[mSize++] = '/';
        }
        const SizeType copyBegin = str[0] == '/' ? 1 : 0;
        const SizeType toCopy = static_cast<SizeType>(str.Size()) - copyBegin;
        memcpy(mPtr + mSize, str.Data() + copyBegin, toCopy);
        mSize += toCopy;
        mPtr[mSize] = '\0';
    }
    return *this;
}

template <typename CharT, typename Alloc>
BasicString<CharT, Alloc>& BasicString<CharT, Alloc>::AppendExtension(
    BasicStringView<CharT> str)
{
    EnsureAlloced(mSize + static_cast<SizeType>(str.Size()) + 1, true);
    Append('.');
    Append(str);
    return *this;
}

template <typename CharT, typename Alloc>
BasicString<CharT, Alloc> BasicString<CharT, Alloc>::operator+(
    BasicStringView<CharT> other) const
{
    BasicString ret{};
    ret.Reserve(mSize + static_cast<SizeType>(other.Size()) + 1);
    ret.Append(BasicStringView<CharT>{*this});
    ret.Append(other);
    return ret;
}

constexpr u64 ToStringID(StringView str)
{
    constexpr u64 fnvOffsetBasis = 14695981039346656037ull;
    constexpr u64 fnvPrime = 1099511628211ull;

    u64 hash = fnvOffsetBasis;

    for (u32 i = 0; i < str.Size(); i++)
    {
        hash = hash ^ static_cast<u8>(str[i]);
        hash = hash * fnvPrime;
    }
    return hash;
}

struct StringID
{
    constexpr StringID(u64 value_ = 0) : value{value_} {}
    constexpr StringID(StringView str) : value{ToStringID(str)} {}
    constexpr StringID(const char* str) : value{ToStringID(StringView{str})} {}

    u64 value;

    constexpr operator u64() const { return value; }
};

constexpr StringID operator""_sid(const char* str, usize)
{
    return ToStringID(str);
}

constexpr bool32 IsDigit(char c)
{
    return c >= '0' && c <= '9';
}

constexpr bool32 IsHex(char c)
{
    return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') ||
           (c >= 'A' && c <= 'A');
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

template <typename T> inline String ToString(T val) = delete;

template <typename T>
    requires IsIntegralV<T>
inline String ToString(T val)
{
    String str{};
    if (val == 0)
        return "0";

    const bool negative = val < 0;

    // Overflow protection
    u32 n;
    if constexpr (IsSignedV<T>)
        n = negative ? static_cast<u32>(-(val + 1)) + 1 : static_cast<u32>(val);
    else
        n = static_cast<u32>(val);

    while (n > 0)
    {
        const int digit = n % 10;
        str.Append(static_cast<char>('0' + digit));
        n /= 10;
    }

    if (negative)
        str.Append('-');

    for (String::SizeType i = 0; i < str.Size() / 2; i++)
    {
        Swap(str[str.Size() - i - 1], str[i]);
    }

    return str;
}
