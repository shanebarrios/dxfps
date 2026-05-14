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

template <typename T> struct Tuple2
{
    T x;
    T y;

    bool operator==(const Tuple2<T>& other) const = default;
};

template <typename T> struct Tuple3
{
    T x;
    T y;
    T z;

    bool operator==(const Tuple3<T>& other) const = default;
};

struct Vec4;

template <> struct Tuple3<float>
{
    float x;
    float y;
    float z;

    bool operator==(const Tuple3<float>& other) const = default;
};

template <typename T> struct Tuple4
{
    T x;
    T y;
    T z;
    T w;

    bool operator==(const Tuple4& other) const = default;
};

template <> struct Tuple4<float>
{
    float x;
    float y;
    float z;
    float w;

    bool operator==(const Tuple4& other) const = default;
};

using Float2 = Tuple2<float>;
using Float3 = Tuple3<float>;
using Float4 = Tuple4<float>;

template <typename T> struct Matrix3
{
    T data[9];
};

template <typename T> struct Matrix4
{
    T data[16];
};
