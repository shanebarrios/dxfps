#pragma once

#include <cstdint>

using u8 = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;
using u64 = uint64_t;

using i8 = int8_t;
using i16 = int16_t;
using i32 = int32_t;
using i64 = int64_t;

using usize = size_t;
using isize = ptrdiff_t;

using bool8 = i8;
using bool32 = i32;
using bool64 = i64;

struct Rect
{
    float x;
    float y;
    float width;
    float height;
};

struct RectInt
{
    int x;
    int y;
    int width;
    int height;
};

template <typename T, usize N> struct Tuple;

template <typename T> struct Tuple<T, 2>
{
    using ValueType = T;
    T x;
    T y;

    bool operator==(const Tuple<T, 2>& other) const = default;

    constexpr T& operator[](usize i)
    {
        constexpr T Tuple::* members[] = {&Tuple::x, &Tuple::y};
        return this->*members[i];
    }

    constexpr const T& operator[](usize i) const
    {
        constexpr T Tuple::* members[] = {&Tuple::x, &Tuple::y};
        return this->*members[i];
    }
};

template <typename T> struct Tuple<T, 3>
{
    using ValueType = T;
    T x;
    T y;
    T z;

    bool operator==(const Tuple<T, 3>& other) const = default;
    constexpr T& operator[](usize i)
    {
        constexpr T Tuple::* members[] = {&Tuple::x, &Tuple::y, &Tuple::z};
        return this->*members[i];
    }

    constexpr const T& operator[](usize i) const
    {
        constexpr T Tuple::* members[] = {&Tuple::x, &Tuple::y, &Tuple::z};
        return this->*members[i];
    }
};

template <typename T> struct Tuple<T, 4>
{
    using ValueType = T;
    T x;
    T y;
    T z;
    T w;

    bool operator==(const Tuple<T, 4>& other) const = default;

    constexpr T& operator[](usize i)
    {
        constexpr T Tuple::* members[] = {&Tuple::x, &Tuple::y, &Tuple::z,
                                          &Tuple::w};
        return this->*members[i];
    }

    constexpr const T& operator[](usize i) const
    {
        constexpr T Tuple::* members[] = {&Tuple::x, &Tuple::y, &Tuple::z,
                                          &Tuple::w};
        return this->*members[i];
    }
};

template <typename T> using Tuple2 = Tuple<T, 2>;
template <typename T> using Tuple3 = Tuple<T, 3>;
template <typename T> using Tuple4 = Tuple<T, 4>;

using Float2 = Tuple2<float>;
using Float3 = Tuple3<float>;
using Float4 = Tuple4<float>;

using Int2 = Tuple2<int>;
using Int3 = Tuple3<int>;
using Int4 = Tuple4<int>;

using Uint2 = Tuple2<u32>;
using Uint3 = Tuple3<u32>;
using Uint4 = Tuple4<u32>;

template <typename T> struct Matrix3
{
    T data[9];
};

template <typename T> struct Matrix4
{
    T data[16];
};

template <typename T> struct AssetHandle
{
    u32 index;
    u32 gen;

    T* operator->();
    const T* operator->() const;

    T& operator*();
    const T& operator*() const;

    T* Get() { return operator->(); }
    const T* Get() const { return operator->(); }

    bool operator==(const AssetHandle<T>& other) const
    {
        return index == other.index && gen == other.gen;
    }

    bool operator!=(const AssetHandle<T>& other) const
    {
        return !(*this == other);
    }

    explicit operator bool() const { return (*this).operator->() != nullptr; }

    bool operator!() const { return (*this).operator->() == nullptr; }
};
