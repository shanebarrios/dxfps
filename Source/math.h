#pragma once
#include "Common.h"
#include <immintrin.h>
#include <cmath>
#include "Utility.h"

#if defined(_MSC_VER)
#define VECTORCALL __vectorcall
#else
#define VECTORCALL
#endif

// TODO: Lookup minmax polynomial approximation for trig functions
// TODO: Add strongly typed FastPoint3, FastVec3, and FastDir3 (maybe even
// FastMat*?)

template <typename T, size_t N, size_t M>
struct Matrix;

template <typename T, size_t N>
using SquareMatrix = Matrix<T, N, N>;

using Mat4f = SquareMatrix<float, 4>;
using Mat3f = SquareMatrix<float, 3>;

template <typename T>
struct Vec2;

template <typename T>
struct Vec3;

template <typename T>
struct Vec4;

using Vec2f = Vec2<float>;
using Vec2i = Vec2<int>;

using Vec3f = Vec3<float>;
using Vec3i = Vec3<int>;

using Vec4f = Vec4<float>;
using Vec4i = Vec4<int>;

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

struct alignas(16) FastVec
{
    __m128 data;

    static FastVec Zero();

    static FastVec Repeat(float k);

    static FastVec FromPoint3(const Vec3f& v);

    static FastVec FromDir3(const Vec3f& v);

    FastVec() = default;
    FastVec(__m128 _data) : data{_data} {}
    FastVec(float x, float y, float z, float w) : data{_mm_set_ps(w, z, y, x)}
    {
    }

    FastVec(const float* xs) : data{_mm_loadu_ps(xs)} {}

    FastVec(const float* xs, float w) : data{_mm_set_ps(w, xs[2], xs[1], xs[0])}
    {
    }

    FastVec(const Vec3f& v, float w);
    FastVec(const Vec4f& v);

    float GetX() const { return _mm_cvtss_f32(data); }

    FastVec VECTORCALL operator*(const FastVec other) const;

    FastVec VECTORCALL operator+(const FastVec other) const;

    FastVec VECTORCALL operator-(const FastVec other) const;

    FastVec operator*(float k) const;

    FastVec operator/(float k) const;

    FastVec operator-() const;

    FastVec operator+() const { return *this; }

    FastVec& VECTORCALL operator*=(const FastVec other);

    FastVec& VECTORCALL operator+=(const FastVec other);

    FastVec& VECTORCALL operator-=(const FastVec other);

    FastVec& operator*=(float k);
    FastVec& operator/=(float k);

    friend FastVec VECTORCALL operator*(float, const FastVec);

    operator __m128() const { return data; }
};

struct alignas(16) FastMat
{
    __m128 rows[4];

    static FastMat Identity();

    static FastMat Scale(float x, float y, float z);

    static FastMat Translate(float x, float y, float z);

    static FastMat RotateX(float theta);

    static FastMat RotateY(float theta);

    static FastMat RotateZ(float theta);

    static FastMat VECTORCALL RotateAxis(const FastVec axis, float theta);

    static FastMat VECTORCALL LookAt(const FastVec eye, const FastVec focus,
                                     const FastVec up);

    static FastMat VECTORCALL InvFrame(const FastVec right, const FastVec up,
                                       const FastVec forward,
                                       const FastVec translation);

    static FastMat Projection(float vfov, float near, float far, float aspect);

    FastMat() = default;
    FastMat(float a00, float a01, float a02, float a03, float a10, float a11,
            float a12, float a13, float a20, float a21, float a22, float a23,
            float a30, float a31, float a32, float a33);

    constexpr FastMat(__m128 v1, __m128 v2, __m128 v3, __m128 v4)
        : rows{v1, v2, v3, v4}
    {
    }

    FastMat(const Mat3f& m);
    FastMat(const Mat4f& m);

    FastMat VECTORCALL operator*(const FastMat other) const;

    FastMat VECTORCALL operator+(const FastMat other) const;

    FastMat VECTORCALL operator-(const FastMat other) const;

    FastMat operator*(float k) const;
    FastMat operator/(float k) const;

    FastMat operator-() const;

    FastMat operator+() const { return *this; };

    FastMat& VECTORCALL operator*=(const FastMat other);

    FastMat& VECTORCALL operator+=(const FastMat other);

    FastMat& VECTORCALL operator-=(const FastMat other);

    FastMat& operator*=(float k);
    FastMat& operator/=(float k);

    friend FastMat VECTORCALL operator*(float, const FastMat);
};

template <typename T>
struct Vec2
{
    T x;
    T y;
};

template <typename T>
struct Vec3
{
    T x;
    T y;
    T z;
};

template <typename T>
struct Vec4
{
    T x;
    T y;
    T z;
    T w;
};

template <>
struct Vec3<float>
{
    float x;
    float y;
    float z;

    constexpr Vec3() = default;

    constexpr Vec3(float _x, float _y, float _z) : x{_x}, y{_y}, z{_z} {}

    Vec3(const FastVec v)
    {
        alignas(16) float buf[4];
        _mm_store_ps(buf, v);
        x = buf[0];
        y = buf[1];
        z = buf[2];
    }
};

template <>
struct Vec4<float>
{
    float x;
    float y;
    float z;
    float w;

    constexpr Vec4(float _x, float _y, float _z, float _w)
        : x{_x}, y{_y}, z{_z}, w{_w}
    {
    }

    Vec4(const FastVec v) { _mm_storeu_ps(reinterpret_cast<float*>(this), v); }
};

struct Rect
{
    float x;
    float y;
    float width;
    float height;
};

template <typename T, size_t N, size_t M>
struct Matrix
{
    static constexpr size_t Rows = N;
    static constexpr size_t Cols = M;
    static constexpr size_t Length = N * M;

    union {
        T data[Length];
        T rows[Rows][Cols];
    };

    Matrix() = default;

    Matrix(const FastMat m)
        requires(Rows <= 4 && Cols <= 4 && std::is_same_v<T, float>)
    {
        if constexpr (Cols == 4)
        {
            for (size_t i = 0; i < Rows; i++)
            {
                _mm_storeu_ps(rows[i], m.rows[i]);
            }
        }
        else
        {
            alignas(16) float row[4];
            for (size_t i = 0; i < Rows; i++)
            {
                _mm_store_ps(row, m.rows[i]);
                for (size_t j = 0; j < Cols; j++)
                {
                    rows[i][j] = row[j];
                }
            }
        }
    }
};

FastMat VECTORCALL Mat4Transpose(const FastMat m);

FastMat VECTORCALL Mat3Transpose(const FastMat m);

FastMat VECTORCALL Mat4Multiply(const FastMat m1, const FastMat& m2);

FastMat VECTORCALL Mat4Inverse(const FastMat m);

// NOTE: `m` must be of the form Scale * Rotation * Translation
FastMat VECTORCALL SRTInverse(const FastMat m);

// NOTE: `m` must be of the form Rotation * Translation
FastMat VECTORCALL RTInverse(const FastMat m);

FastVec VECTORCALL Vec3Dot(const FastVec v1, const FastVec v2);

float VECTORCALL Vec3DotScalar(const FastVec v1, const FastVec v2);

FastVec VECTORCALL Vec3Normalized(const FastVec v);

FastVec VECTORCALL Vec3Cross(const FastVec v1, const FastVec v2);

FastVec VECTORCALL Vec4Transform(const FastVec v, const FastMat m);

FastVec VECTORCALL Point3Transform(const FastVec p, const FastMat m);

FastVec VECTORCALL Dir3Transform(const FastVec v, const FastMat m);

// -----  definitions ------

inline FastMat FastMat::Identity()
{
    // clang-format off
    return FastMat{1.0f, 0.0f, 0.0f, 0.0f, 
                0.0f, 1.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 1.0f, 0.0f, 
                0.0f, 0.0f, 0.0f, 1.0f};
    // clang-format on
}

inline FastMat FastMat::Scale(float x, float y, float z)
{
    // clang-format off
    return FastMat{x,    0.0f, 0.0f, 0.0f, 
                   0.0f, y   , 0.0f, 0.0f,
                   0.0f, 0.0f, z   , 0.0f, 
                   0.0f, 0.0f, 0.0f, 1.0f};
    // clang-format on
}

inline FastMat FastMat::Translate(float x, float y, float z)
{
    // clang-format off
    return FastMat{1.0f, 0.0f, 0.0f, 0.0f, 
                   0.0f, 1.0f, 0.0f, 0.0f,
                   0.0f, 0.0f, 1.0f, 0.0f, 
                   x   , y   , z   , 1.0f};
    // clang-format on
}

inline FastMat FastMat::RotateX(float theta)
{
    const float c = std::cosf(theta);
    const float s = std::sinf(theta);
    // clang-format off
    return FastMat{1.0f, 0.0f, 0.0f, 0.0f, 
                   0.0f, c   , s   , 0.0f,
                   0.0f, -s  , c   , 0.0f, 
                   0.0f, 0.0f, 0.0f, 1.0f};
    // clang-format on
}

inline FastMat FastMat::RotateY(float theta)
{
    const float c = std::cosf(theta);
    const float s = std::sinf(theta);
    // clang-format off
    return FastMat{c   , 0.0f, -s  , 0.0f, 
                   0.0f, 1.0f, 0.0f, 0.0f,
                   s   , 0.0f, c   , 0.0f, 
                   0.0f, 0.0f, 0.0f, 1.0f};
    // clang-format on
}

inline FastMat FastMat::RotateZ(float theta)
{
    const float c = std::cosf(theta);
    const float s = std::sinf(theta);
    // clang-format off
    return FastMat{c   , s  ,  0.0f, 0.0f, 
                   -s  , c  ,  0.0f, 0.0f,
                   0.0f, 0.0f, 1.0f, 0.0f, 
                   0.0f, 0.0f, 0.0f, 1.0f};
    // clang-format on
}

inline FastMat VECTORCALL FastMat::RotateAxis(const FastVec axis, float theta)
{
    const FastVec normalized = Vec3Normalized(axis);

    const float c = std::cosf(theta);
    const float s = std::sinf(theta);
    alignas(16) float data[4];
    _mm_store_ps(data, normalized);
    const float x = data[0];
    const float y = data[1];
    const float z = data[2];
    const float t = 1.0f - c;

    // clang-format off
    return FastMat{c + t*x*x  , t*x*y + s*z, t*x*z - s*y, 0.0f,
                   t*x*y - s*z, c + t*y*y  , t*y*z + s*x, 0.0f,
                   t*x*z + s*y, t*y*z - s*x, c + t*z*z  , 0.0f,
                   0.0f,        0.0f       , 0.0f       , 1.0f};
    // clang-format on
}

inline FastMat VECTORCALL FastMat::LookAt(const FastVec eye,
                                          const FastVec focus, const FastVec up)
{
    // v suffix means vector (for simd)
    const FastVec fv = Vec3Normalized(focus - eye);
    const FastVec rv = Vec3Normalized(Vec3Cross(up, fv));
    const FastVec uv = Vec3Cross(fv, rv);

    alignas(16) float f[4], r[4], u[4];
    _mm_store_ps(f, fv);
    _mm_store_ps(r, rv);
    _mm_store_ps(u, uv);

    // clang-format off
    return FastMat{r[0], u[0], f[0], 0.0f,
                   r[1], u[1], f[1], 0.0f,
                   r[2], u[2], f[2], 0.0f,
                   -Vec3DotScalar(rv, eye), -Vec3DotScalar(uv, eye), 
                   -Vec3DotScalar(fv, eye), 1.0f};
    // clang-format on
}

inline FastMat VECTORCALL FastMat::InvFrame(const FastVec right,
                                            const FastVec up,
                                            const FastVec forward,
                                            const FastVec translation)
{
    alignas(16) float f[4], r[4], u[4];
    _mm_store_ps(f, forward);
    _mm_store_ps(r, right);
    _mm_store_ps(u, up);

    // clang-format off
    return FastMat{r[0], u[0], f[0], 0.0f,
                   r[1], u[1], f[1], 0.0f,
                   r[2], u[2], f[2], 0.0f,
                   -Vec3DotScalar(r, translation), -Vec3DotScalar(up, translation), 
                   -Vec3DotScalar(f, translation), 1.0f};
}

// Dumb Windows decides to #define near and far
inline FastMat FastMat::Projection(float vfov, float near_, float far_,
                                   float aspect)
{
    const float t1 = 1.0f / std::tanf(vfov * 0.5f);
    const float t2 = far_ / (far_ - near_);
    return FastMat{t1 / aspect, 0.0f, 0.0f, 0.0f, 0.0f, t1,   0.0f,       0.0f,
                   0.0f,        0.0f, t2,   1.0f, 0.0f, 0.0f, -t2 * near_, 0.0f};
}

inline FastVec FastVec::Zero()
{
    return _mm_setzero_ps();
}

inline FastVec FastVec::Repeat(float k)
{
    return _mm_set1_ps(k);
}

inline FastVec FastVec::FromPoint3(const Vec3f& v)
{
    return FastVec{v, 1.0f};
}

inline FastVec FastVec::FromDir3(const Vec3f& v)
{
    return FastVec{v, 0.0f};
}

inline FastVec VECTORCALL Vec3Dot(const FastVec v1, const FastVec v2)
{
    return _mm_dp_ps(v1, v2, 0x7F);
}

inline float VECTORCALL Vec3DotScalar(const FastVec v1, const FastVec v2)
{
    return Vec3Dot(v1, v2).GetX();
}

inline FastVec VECTORCALL Vec3Normalized(const FastVec v)
{
    __m128 normSq = _mm_dp_ps(v, v, 0x7F);
    __m128 norm = _mm_sqrt_ps(normSq);
    return _mm_div_ps(v, norm);
}

inline FastVec VECTORCALL Vec3Cross(const FastVec v1, const FastVec v2)
{
    __m128 tmp1 = _mm_shuffle_ps(v1, v1, _MM_SHUFFLE(3, 0, 2, 1));
    __m128 tmp2 = _mm_shuffle_ps(v1, v1, _MM_SHUFFLE(3, 1, 0, 2));
    __m128 tmp3 = _mm_shuffle_ps(v2, v2, _MM_SHUFFLE(3, 1, 0, 2));
    __m128 tmp4 = _mm_shuffle_ps(v2, v2, _MM_SHUFFLE(3, 0, 2, 1));

    return _mm_fmsub_ps(tmp1, tmp3, _mm_mul_ps(tmp2, tmp4));
}

inline FastVec VECTORCALL Vec4Transform(const FastVec v, const FastMat m1)
{
    __m128 x = _mm_shuffle_ps(v.data, v.data, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(v.data, v.data, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(v.data, v.data, _MM_SHUFFLE(2, 2, 2, 2));
    __m128 w = _mm_shuffle_ps(v.data, v.data, _MM_SHUFFLE(3, 3, 3, 3));

    __m128 resA = _mm_fmadd_ps(x, m1.rows[0], _mm_mul_ps(y, m1.rows[1]));
    __m128 resB = _mm_fmadd_ps(z, m1.rows[2], _mm_mul_ps(w, m1.rows[3]));
    return _mm_add_ps(resA, resB);
}

inline FastVec VECTORCALL Point3Transform(const FastVec v, const FastMat m1)
{
    __m128 x = _mm_shuffle_ps(v.data, v.data, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(v.data, v.data, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(v.data, v.data, _MM_SHUFFLE(2, 2, 2, 2));

    __m128 resA = _mm_fmadd_ps(x, m1.rows[0], _mm_mul_ps(y, m1.rows[1]));
    __m128 resB = _mm_fmadd_ps(z, m1.rows[2], m1.rows[3]);
    return _mm_add_ps(resA, resB);
}

inline FastVec VECTORCALL Dir3Transform(const FastVec v, const FastMat m1)
{
    __m128 x = _mm_shuffle_ps(v.data, v.data, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(v.data, v.data, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(v.data, v.data, _MM_SHUFFLE(2, 2, 2, 2));

    __m128 resA = _mm_fmadd_ps(x, m1.rows[0], _mm_mul_ps(y, m1.rows[1]));
    __m128 resB = _mm_mul_ps(z, m1.rows[2]);
    return _mm_add_ps(resA, resB);
}

inline FastMat VECTORCALL Mat4Multiply(const FastMat m1, const FastMat& m2)
{
    FastMat out;
    for (int i = 0; i < 4; i++)
    {
        __m128 row = m1.rows[i];
        __m128 x = _mm_shuffle_ps(row, row, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 y = _mm_shuffle_ps(row, row, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 z = _mm_shuffle_ps(row, row, _MM_SHUFFLE(2, 2, 2, 2));
        __m128 w = _mm_shuffle_ps(row, row, _MM_SHUFFLE(3, 3, 3, 3));

        __m128 resA = _mm_fmadd_ps(x, m2.rows[0], _mm_mul_ps(y, m2.rows[1]));
        __m128 resB = _mm_fmadd_ps(z, m2.rows[2], _mm_mul_ps(w, m2.rows[3]));
        out.rows[i] = _mm_add_ps(resA, resB);
    }
    return out;
}

inline FastMat VECTORCALL Mat4Inverse(const FastMat m)
{
    // TODO
    return m;
}

inline FastMat VECTORCALL SRTInverse(const FastMat m)
{
    __m128 xNormSq = _mm_dp_ps(m.rows[0], m.rows[0], 0x7F);
    __m128 yNormSq = _mm_dp_ps(m.rows[1], m.rows[1], 0x7F);
    __m128 zNormSq = _mm_dp_ps(m.rows[2], m.rows[2], 0x7F);

    __m128 xs = _mm_div_ps(m.rows[0], xNormSq);
    __m128 ys = _mm_div_ps(m.rows[1], yNormSq);
    __m128 zs = _mm_div_ps(m.rows[2], zNormSq);

    __m128 tmp1 = _mm_unpacklo_ps(xs, ys);
    __m128 tmp2 = _mm_unpackhi_ps(xs, ys);

    __m128 tDotX = _mm_dp_ps(m.rows[3], xs, 0x71);
    __m128 tDotY = _mm_dp_ps(m.rows[3], ys, 0x71);
    __m128 tDotZ = _mm_dp_ps(m.rows[3], zs, 0x71);

    FastMat out;
    out.rows[0] = _mm_shuffle_ps(tmp1, zs, _MM_SHUFFLE(3, 0, 1, 0));
    out.rows[1] = _mm_shuffle_ps(tmp1, zs, _MM_SHUFFLE(3, 1, 3, 2));
    out.rows[2] = _mm_shuffle_ps(tmp2, zs, _MM_SHUFFLE(3, 2, 1, 0));
    out.rows[3] = _mm_set_ps(1.0f, -_mm_cvtss_f32(tDotZ), -_mm_cvtss_f32(tDotY),
                             -_mm_cvtss_f32(tDotX));

    return out;
}

inline FastMat VECTORCALL RTInverse(const FastMat m)
{
    __m128 tDotX = _mm_dp_ps(m.rows[3], m.rows[0], 0x71);
    __m128 tDotY = _mm_dp_ps(m.rows[3], m.rows[1], 0x71);
    __m128 tDotZ = _mm_dp_ps(m.rows[3], m.rows[2], 0x71);

    __m128 tmp1 = _mm_unpacklo_ps(m.rows[0], m.rows[1]);
    __m128 tmp2 = _mm_unpackhi_ps(m.rows[0], m.rows[1]);

    FastMat out;
    out.rows[0] = _mm_shuffle_ps(tmp1, m.rows[2], _MM_SHUFFLE(3, 0, 1, 0));
    out.rows[1] = _mm_shuffle_ps(tmp1, m.rows[2], _MM_SHUFFLE(3, 1, 3, 2));
    out.rows[2] = _mm_shuffle_ps(tmp2, m.rows[2], _MM_SHUFFLE(3, 2, 1, 0));
    out.rows[3] = _mm_set_ps(1.0f, -_mm_cvtss_f32(tDotZ), -_mm_cvtss_f32(tDotY),
                             -_mm_cvtss_f32(tDotX));
    return out;
}

inline FastMat VECTORCALL Mat4Transpose(const FastMat m)
{
    __m128 tmp1 = _mm_unpacklo_ps(m.rows[0], m.rows[1]);
    __m128 tmp2 = _mm_unpackhi_ps(m.rows[0], m.rows[1]);
    __m128 tmp3 = _mm_unpacklo_ps(m.rows[2], m.rows[3]);
    __m128 tmp4 = _mm_unpackhi_ps(m.rows[2], m.rows[3]);

    return {_mm_movelh_ps(tmp1, tmp3), _mm_movehl_ps(tmp3, tmp1),
            _mm_movelh_ps(tmp2, tmp4), _mm_movehl_ps(tmp4, tmp2)};
}

inline FastMat VECTORCALL Mat3Transpose(const FastMat m)
{
    __m128 tmp1 = _mm_unpacklo_ps(m.rows[0], m.rows[1]);
    __m128 tmp2 = _mm_unpackhi_ps(m.rows[0], m.rows[1]);

    return {_mm_shuffle_ps(tmp1, m.rows[2], _MM_SHUFFLE(3, 0, 1, 0)),
            _mm_shuffle_ps(tmp1, m.rows[2], _MM_SHUFFLE(3, 1, 3, 2)),
            _mm_shuffle_ps(tmp2, m.rows[2], _MM_SHUFFLE(3, 2, 1, 0)),
            m.rows[3]};
}

inline FastMat VECTORCALL Mat4Sub(const FastMat m1, const FastMat& m2)
{
    return FastMat{
        _mm_sub_ps(m1.rows[0], m2.rows[0]), _mm_sub_ps(m1.rows[1], m2.rows[1]),
        _mm_sub_ps(m1.rows[2], m2.rows[2]), _mm_sub_ps(m1.rows[3], m2.rows[3])};
}

inline FastVec::FastVec(const Vec3f& v, float w)
{
    data = _mm_set_ps(w, v.z, v.y, v.x);
}

inline FastVec::FastVec(const Vec4f& v)
{
    data = _mm_loadu_ps(reinterpret_cast<const float*>(&v));
}

inline FastMat::FastMat(float a00, float a01, float a02, float a03, float a10,
                        float a11, float a12, float a13, float a20, float a21,
                        float a22, float a23, float a30, float a31, float a32,
                        float a33)
{
    rows[0] = _mm_set_ps(a03, a02, a01, a00);
    rows[1] = _mm_set_ps(a13, a12, a11, a10);
    rows[2] = _mm_set_ps(a23, a22, a21, a20);
    rows[3] = _mm_set_ps(a33, a32, a31, a30);
}

inline FastMat::FastMat(const Mat3f& m)
{
    rows[0] = _mm_set_ps(0.0f, m.data[2], m.data[1], m.data[0]);
    rows[1] = _mm_set_ps(0.0f, m.data[5], m.data[4], m.data[3]);
    rows[2] = _mm_set_ps(0.0f, m.data[8], m.data[7], m.data[6]);
    rows[3] = _mm_set_ps(1.0f, 0.0f, 0.0f, 0.0f);
}

inline FastMat::FastMat(const Mat4f& m)
{
    rows[0] = _mm_loadu_ps(m.rows[0]);
    rows[1] = _mm_loadu_ps(m.rows[1]);
    rows[2] = _mm_loadu_ps(m.rows[2]);
    rows[3] = _mm_loadu_ps(m.rows[3]);
}

inline FastMat VECTORCALL FastMat::operator*(const FastMat other) const
{
    return Mat4Multiply(*this, other);
}

inline FastMat VECTORCALL FastMat::operator+(const FastMat other) const
{
    return FastMat{
        _mm_add_ps(rows[0], other.rows[0]), _mm_add_ps(rows[1], other.rows[1]),
        _mm_add_ps(rows[2], other.rows[2]), _mm_add_ps(rows[3], other.rows[3])};
}

inline FastMat VECTORCALL FastMat::operator-(const FastMat other) const
{
    return FastMat{
        _mm_sub_ps(rows[0], other.rows[0]), _mm_sub_ps(rows[1], other.rows[1]),
        _mm_sub_ps(rows[2], other.rows[2]), _mm_sub_ps(rows[3], other.rows[3])};
}

inline FastMat FastMat::operator*(float k) const
{
    __m128 scale = _mm_broadcast_ss(&k);
    return FastMat{_mm_mul_ps(rows[0], scale), _mm_mul_ps(rows[1], scale),
                   _mm_mul_ps(rows[2], scale), _mm_mul_ps(rows[3], scale)};
}

inline FastMat FastMat::operator/(float k) const
{
    const float inv = 1.0f / k;
    __m128 scale = _mm_broadcast_ss(&inv);
    return FastMat{_mm_mul_ps(rows[0], scale), _mm_mul_ps(rows[1], scale),
                   _mm_mul_ps(rows[2], scale), _mm_mul_ps(rows[3], scale)};
}

inline FastMat FastMat::operator-() const
{
    __m128 zero = _mm_set1_ps(-0.0f);
    return FastMat{_mm_xor_ps(zero, rows[0]), _mm_xor_ps(zero, rows[1]),
                   _mm_xor_ps(zero, rows[2]), _mm_xor_ps(zero, rows[3])};
}

inline FastMat& VECTORCALL FastMat::operator*=(const FastMat other)
{
    *this = Mat4Multiply(*this, other);
    return *this;
}

inline FastMat& VECTORCALL FastMat::operator+=(const FastMat other)
{
    *this = *this + other;
    return *this;
}

inline FastMat& VECTORCALL FastMat::operator-=(const FastMat other)
{
    *this = *this - other;
    return *this;
}

inline FastMat VECTORCALL operator*(float k, const FastMat m)
{
    return m * k;
}

inline FastVec VECTORCALL FastVec::operator*(const FastVec other) const
{
    return _mm_mul_ps(data, other.data);
}

inline FastVec VECTORCALL FastVec::operator+(const FastVec other) const
{
    return _mm_add_ps(data, other.data);
}

inline FastVec VECTORCALL FastVec::operator-(const FastVec other) const
{
    return _mm_sub_ps(data, other.data);
}

inline FastVec FastVec::operator*(float k) const
{
    return _mm_mul_ps(data, _mm_set1_ps(k));
}

inline FastVec FastVec::operator/(float k) const
{
    return _mm_mul_ps(data, _mm_set1_ps(1.0f / k));
}

inline FastVec FastVec::operator-() const
{
    __m128 zero = _mm_set1_ps(-0.0f);
    return _mm_xor_ps(data, zero);
}

inline FastVec& FastVec::operator*=(const FastVec other)
{
    data = _mm_mul_ps(data, other.data);
    return *this;
}

inline FastVec& FastVec::operator+=(const FastVec other)
{
    data = _mm_add_ps(data, other.data);
    return *this;
}

inline FastVec& FastVec::operator-=(const FastVec other)
{
    data = _mm_sub_ps(data, other.data);
    return *this;
}

inline FastVec& FastVec::operator*=(float k)
{
    data = _mm_mul_ps(data, _mm_set1_ps(k));
    return *this;
}

inline FastVec& FastVec::operator/=(float k)
{
    data = _mm_mul_ps(data, _mm_set1_ps(1.0f / k));
    return *this;
}

inline FastVec VECTORCALL operator*(float k, const FastVec v)
{
    return v * k;
}
