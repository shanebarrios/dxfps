#pragma once

#include "Core/Memory.h"
#include "Lib/Assert.h"
#include "Lib/Types.h"

extern "C"
{
    void* memcpy(void* dst, const void* src, usize n);
}

template <typename To, typename From> constexpr To BitCast(const From& from) 
{
    return __builtin_bit_cast(To, from);
}

constexpr bool IsConstantEvaluated()
{
    return __builtin_is_constant_evaluated();
}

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

template <typename T> struct RemoveReference
{
    using Type = T;
};

template <typename T> struct RemoveReference<T&>
{
    using Type = T;
};

template <typename T> struct RemoveConst
{
    using Type = T;
};

template <typename T> struct RemoveConst<const T>
{
    using Type = T;
};

template <typename T> struct RemoveCV
{
    using Type = T;
};

template <typename T> struct RemoveCV<const T>
{
    using Type = T;
};

template <typename T> struct RemoveCV<volatile T>
{
    using Type = T;
};

template <typename T> struct RemoveCV<const volatile T>
{
    using Type = T;
};

template <typename T> struct RemoveReference<T&&>
{
    using Type = T;
};

template <typename T> struct IsEmpty
{
    // TODO: this might be MSVC specific
    static constexpr bool Value = __is_empty(T);
};

template <typename T, T t> struct IntegralConstant
{
    static constexpr T Value = t;
    using Type = T;

    constexpr operator Type() const { return Value; }
};

template <bool B, typename T1, typename T2> struct Conditional
{
    using Type = T1;
};

template <typename T1, typename T2> struct Conditional<false, T1, T2>
{
    using Type = T2;
};

template <bool B> using BoolConstant = IntegralConstant<bool, B>;

template <typename T, typename U> struct IsSame : FalseType
{
};

template <typename T> struct IsSame<T, T> : TrueType
{
};

template <typename T, typename U>
inline constexpr bool IsSameV = IsSame<T, U>::Value;

template <typename T, typename U>
concept SameAs = IsSameV<T, U>;

template <typename T, typename... Ts> struct IsAnyOf : FalseType
{
};

template <typename T, typename First, typename... Rest>
struct IsAnyOf<T, First, Rest...>
    : Conditional<IsSame<T, First>::Value, TrueType, IsAnyOf<T, Rest...>>::Type
{
};

template <typename T, typename... Ts>
inline constexpr bool IsAnyOfV = IsAnyOf<T, Ts...>::Value;

template <typename T>
struct IsTriviallyConstructible : BoolConstant<__is_trivially_constructible(T)>
{
};

template <typename T>
inline constexpr bool IsTriviallyConstructibleV =
    IsTriviallyConstructible<T>::Value;

template <typename T>
struct IsTriviallyCopyable : BoolConstant<__is_trivially_copyable(T)>
{
};

template <typename T>
inline constexpr bool IsTriviallyCopyableV = IsTriviallyCopyable<T>::Value;

template <typename T>
struct IsTriviallyDestructible : BoolConstant<__is_trivially_destructible(T)>
{
};

template <typename T>
inline constexpr bool IsTriviallyDestructibleV =
    IsTriviallyDestructible<T>::Value;

template <typename T>
struct IsIntegral : IsAnyOf<typename RemoveCV<T>::Type, u8, u16, u32, u64, i8,
                            i16, i32, i64, usize, isize>
{
};

template <typename T> inline constexpr bool IsIntegralV = IsIntegral<T>::Value;

template <typename T>
struct IsFloatingPoint
    : IsAnyOf<typename RemoveCV<T>::Type, float, double, long double>
{
};

template <typename T>
inline constexpr bool IsFloatingPointV = IsFloatingPoint<T>::Value;

template <typename T> struct IsEnum : BoolConstant<__is_enum(T)>
{
};

template <typename T> struct IsPointer : FalseType
{
};

template <typename T> struct IsPointer<T*> : TrueType
{
};

template <typename T> inline constexpr bool IsPointerV = IsPointer<T>::Value;

template <typename T>
struct IsSigned : IsAnyOf<typename RemoveCV<T>::Type, i8, i16, i32, i64>
{
};

template <typename T> inline constexpr bool IsSignedV = IsSigned<T>::Value;

template <typename T> inline constexpr bool IsEnumV = IsEnum<T>::Value;

template <typename T>
concept Integral = requires(T t) { requires IsIntegral<T>::Value; };

template <typename T> struct IsConst
{
    static constexpr bool Value = false;
};

template <typename T> struct IsConst<const T>
{
    static constexpr bool Value = true;
};

template <typename T> struct UnderlyingType
{
    using Type = __underlying_type(T);
};

template <typename E> constexpr auto ToUnderlying(E e)
{
    return static_cast<UnderlyingType<E>::Type>(e);
}

template <typename T> constexpr RemoveReference<T>::Type&& Move(T&& t)
{
    return static_cast<RemoveReference<T>::Type&&>(t);
}

template <typename T>
constexpr T&& Forward(typename RemoveReference<T>::Type& t)
{
    return static_cast<T&&>(t);
}

template <typename T, typename U> struct Pair
{
    T first;
    U second;
};

template <typename T>
constexpr void CopyRange(T* dst, const T* src, usize count)
{
    if constexpr (IsTriviallyCopyable<T>::Value)
    {
        if (!IsConstantEvaluated())
        {
            memcpy(dst, src, count * sizeof(T));
        }
        else
        {
            for (usize i = 0; i < count; i++)
                ::new (dst + i) T(src[i]);
        }
    }
    else
    {
        for (usize i = 0; i < count; i++)
        {
            ::new (dst + i) T(src[i]);
        }
    }
}

template <typename T> inline void MoveRange(T* dst, T* src, usize count)
{
    if constexpr (IsTriviallyCopyable<T>::Value)
    {
        memcpy(dst, src, count * sizeof(T));
    }
    else
    {
        for (usize i = 0; i < count; i++)
        {
            ::new (dst + i) T(Move(src[i]));
            src[i].~T();
        }
    }
}

template <typename It> struct IteratorTraits
{
    using ValueType = It::ValueType;
};

template <typename T> struct IteratorTraits<T*>
{
    using ValueType = T;
};

template <typename T, typename U> constexpr auto AlignUp(T val, U align)
{
    ASSERT((align & (align - 1)) == 0);
    return (val + align - 1) & ~(align - 1);
}

struct NullOptT
{
};

inline constexpr NullOptT NullOpt = NullOptT{};

template <typename T> class Optional
{
  public:
    constexpr Optional() : mHasValue{false} {}
    constexpr Optional(NullOptT) : mHasValue{false} {}
    constexpr ~Optional() { Reset(); }

    constexpr Optional(const T& t) : mHasValue{true} { new (&mStorage) T(t); }
    constexpr Optional(T&& t) : mHasValue{true} { new (&mStorage) T(Move(t)); }
    constexpr Optional(Optional&& other) : mHasValue{other.mHasValue}
    {
        if (mHasValue)
        {
            new (&mStorage) T(Move(other.Value()));
            other.Reset();
        }
    }
    constexpr Optional(const Optional& other) : mHasValue{other.mHasValue}
    {
        if (mHasValue)
        {
            new (&mStorage) T(other.Value());
        }
    }
    constexpr Optional& operator=(const Optional& other)
    {
        if (this != &other)
        {
            if (mHasValue)
                Reset();
            if (other.mHasValue)
            {
                new (&mStorage) T(other.Value());
                mHasValue = true;
            }
        }
        return *this;
    }
    constexpr Optional& operator=(Optional&& other)
    {
        if (this != &other)
        {
            if (mHasValue)
                Reset();
            if (other.mHasValue)
            {
                new (&mStorage) T(Move(other.Value()));
                mHasValue = true;
                other.Reset();
            }
        }
        return *this;
    }

    template <typename... Args> constexpr void Emplace(Args&&... args)
    {
        Reset();
        new (&mStorage) T(Forward<Args>(args)...);
        mHasValue = true;
    }

    constexpr bool HasValue() const { return mHasValue; }

    constexpr void Reset()
    {
        if (mHasValue)
        {
            Value().~T();
            mHasValue = false;
        }
    }

    constexpr T& Value() { return *reinterpret_cast<T*>(mStorage); }

    constexpr const T& Value() const
    {
        return *reinterpret_cast<const T*>(mStorage);
    }

    constexpr T* operator->() { return reinterpret_cast<T*>(mStorage); }
    constexpr const T* operator->() const
    {
        return reinterpret_cast<const T*>(mStorage);
    }

    constexpr T& operator*() { return Value(); }
    constexpr const T& operator*() const { return Value(); }

    explicit constexpr operator bool() const { return mHasValue; }
    constexpr bool operator!() const { return !mHasValue; }

  private:
    alignas(T) u8 mStorage[sizeof(T)];
    bool mHasValue;
};
