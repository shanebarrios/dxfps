#pragma once

#include "Core/Memory.h"
#include "Lib/Types.h"
#include <cmath>
#include <intrin.h>

namespace Math
{
inline constexpr float Pi = 3.14159265359f;
inline constexpr float Pi2 = 2.0f * Pi;
inline constexpr float InvPi = 1.0f / Pi;
inline constexpr float InvPi2 = 1.0f / (2.0f * Pi);
inline constexpr float Inf = INFINITY;
inline constexpr float NegInf = -INFINITY;
inline constexpr float Sqrt2 = 1.4142135f;

inline constexpr float DegsToRads(float degs)
{
    return degs / 180.0f * Pi;
}

inline constexpr float RadsToDegs(float rads)
{
    return rads * 180.0f / Pi;
}

template <typename T> inline constexpr T Min(T x, T y)
{
    return x < y ? x : y;
}

template <typename T> inline constexpr T Max(T x, T y)
{
    return x > y ? x : y;
}

template <> inline float Min(float x, float y)
{
    const __m128 v1 = _mm_set_ss(x);
    const __m128 v2 = _mm_set_ss(y);
    const __m128 res = _mm_min_ss(v1, v2);
    return _mm_cvtss_f32(res);
}

template <> inline float Max(float x, float y)
{
    const __m128 v1 = _mm_set_ss(x);
    const __m128 v2 = _mm_set_ss(y);
    const __m128 res = _mm_max_ss(v1, v2);
    return _mm_cvtss_f32(res);
}

template <typename T> inline T Clamp(T val, T low, T high)
{
    return Min(Max(val, low), high);
}

inline float Trunc(float x)
{
    const __m128 v = _mm_set_ss(x);
    const __m128 t = _mm_round_ss(v, v, _MM_FROUND_TO_ZERO | _MM_FROUND_NO_EXC);
    return _mm_cvtss_f32(t);
}

inline float FMod(float x, float y)
{
    return x - y * Trunc(x / y);
}

inline float Sin(float x)
{
    float x1 = FMod(x + Pi, 2.0f * Pi) - Pi;
    if (x1 > Pi * 0.5f)
        x1 = Pi - x1;
    if (x1 < -Pi * 0.5f)
        x1 = -Pi - x1;
    const float x2 = x1 * x1;
    return x1 * (0.999999060898976336474926982596043563f +
                 x2 * (-0.166655540927576933646197607200949732f +
                       x2 * (0.00831189980138987918776159520367912155f -
                             0.000184881402886071911033139680005197992f * x2)));
}

inline float Cos(float x)
{
    return Sin(x + Pi * 0.5f);
}

inline float Tan(float x)
{
    return Sin(x) / Cos(x);
}

// TODO: Replace the rest of these with my own implementation
inline float ACos(float x)
{
    return std::acosf(x);
}

inline float ASin(float x)
{
    return std::asinf(x);
}

inline float ATan(float x)
{
    return std::atanf(x);
}

inline float ATan2(float y, float x)
{
    return std::atan2(y, x);
}

inline float Sqrt(float x)
{
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x)));
}

inline float RSqrt(float x)
{
    return _mm_cvtss_f32(_mm_rsqrt_ss(_mm_set_ss(x)));
}

inline float Abs(float x)
{
    const u32 bits = __builtin_bit_cast(u32, x);
    const u32 flipped = bits & (~(1u << 31));
    return __builtin_bit_cast(float, flipped);
}

template <typename T> inline constexpr T Square(T val)
{
    return val * val;
}

inline float Exp(float exp)
{
    return std::expf(exp);
}

inline float Pow(float base, float exp)
{
    return std::pow(base, exp);
}

inline double Pow(double base, double exp)
{
    return std::pow(base, exp);
}

inline float RandInRange(float lower, float upper)
{
    static u32 seed = 0;
    // Stolen from Stack Overflow
    seed = (seed ^ 61) ^ (seed >> 16);
    seed = seed + (seed << 3);
    seed = seed ^ (seed >> 4);
    seed = seed * 0x27d4eb2d;
    seed = seed ^ (seed >> 15);

    return (static_cast<float>(seed) / UINT_MAX) * (upper - lower) + lower;
}

inline constexpr int CeilingDiv(int numer, int denom)
{
    return (numer + denom - 1) / denom;
}

inline float Gaussian(float x, float sigma)
{
    return Exp(-x * x / (2.0f * sigma * sigma));
}

inline constexpr bool SignBit(float number)
{
    const u32 bits = __builtin_bit_cast(u32, number);
    return bits >> 31;
}

inline constexpr u32 ExponentBits(float number)
{
    const u32 bits = __builtin_bit_cast(u32, number);
    return (bits >> 23) & 0xFF;
}

inline constexpr u32 MantissaBits(float number)
{
    const u32 bits = __builtin_bit_cast(u32, number);
    return bits & 0x7FFFFF;
}

// TODO: Maybe use compiler intrinsics for this instead
inline constexpr bool IsNaN(float number)
{
    return ExponentBits(number) == 0xFF && MantissaBits(number) != 0;
}

inline constexpr bool IsInf(float number)
{
    return ExponentBits(number) == 0xFF && MantissaBits(number) == 0;
}

} // namespace Math
