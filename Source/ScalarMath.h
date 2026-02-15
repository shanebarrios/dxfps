#pragma once

#include <cmath>

namespace Math
{
inline constexpr float PI = 3.14159265359f;

inline constexpr float DegsToRads(float degs)
{
    return degs / 180.0f * PI;
}

inline constexpr float RadsToDegs(float rads)
{
    return rads * 180.0f / PI;
}

template <typename T>
inline constexpr T Min(T x, T y)
{
    return x < y ? x : y;
}

template <typename T>
inline constexpr T Max(T x, T y)
{
    return x > y ? x : y;
}

template <>
inline float Min(float x, float y)
{
    return fminf(x, y);
}

template <>
inline float Max(float x, float y)
{
    return fmaxf(x, y);
}

template <typename T>
inline T Clamp(T val, T low, T high)
{
    return Min(Max(val, low), high);
}

inline float Cos(float x)
{
    return std::cos(x);
}

inline float Sin(float x)
{
    return std::sin(x);
}

inline float Tan(float x)
{
    return std::tan(x);
}

inline float ATan2(float y, float x)
{
    return std::atan2(y, x);
}
} // namespace Math
