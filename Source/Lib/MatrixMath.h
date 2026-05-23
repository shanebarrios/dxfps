#pragma once

#if defined(_MSC_VER)
#define VECTORCALL __vectorcall
#else
#define VECTORCALL
#endif

#include "Lib/ScalarMath.h"
#include "Lib/VectorMath.h"

namespace Math
{
struct alignas(16) Mat4
{
    Vec4 rows[4];

    static Mat4 Identity();

    static Mat4 Scale(float x, float y, float z);

    static Mat4 Translate(float x, float y, float z);

    static Mat4 RotateX(float theta);

    static Mat4 RotateY(float theta);

    static Mat4 RotateZ(float theta);

    static Mat4 VECTORCALL QuaternionRotate(const Vec4 quat);

    static Mat4 VECTORCALL Reflect(const Dir3 planeNormal, float d = 0.0f);

    static Mat4 VECTORCALL RotateAxis(const Dir3 axis, float theta);

    static Mat4 VECTORCALL LookAt(const Point3 eye, const Point3 focus,
                                  const Dir3 up);

    static Mat4 VECTORCALL InvFrame(const Dir3 right, const Dir3 up,
                                    const Dir3 forward,
                                    const Point3 translation);

    static Mat4 VECTORCALL Shadow(const Vec4 shadowPlane, const Vec4 light);

    static Mat4 Projection(float vfov, float near_, float far_, float aspect);

    Mat4() = default;
    Mat4(float a00, float a01, float a02, float a03, float a10, float a11,
         float a12, float a13, float a20, float a21, float a22, float a23,
         float a30, float a31, float a32, float a33);

    Mat4(__m128 v1, __m128 v2, __m128 v3, __m128 v4) : rows{v1, v2, v3, v4} {}

    // This is a terrible way of doing this but I'm lazy rn
    Mat4(const float* data)
        : Mat4{data[0],  data[1],  data[2],  data[3], data[4],  data[5],
               data[6],  data[7],  data[8],  data[9], data[10], data[11],
               data[12], data[13], data[14], data[15]}
    {
    }

    Mat4 VECTORCALL operator*(const Mat4 other) const;

    Mat4 VECTORCALL operator+(const Mat4 other) const;

    Mat4 VECTORCALL operator-(const Mat4 other) const;

    Mat4 operator*(float k) const;
    Mat4 operator/(float k) const;

    Mat4 operator-() const;

    Mat4 operator+() const { return *this; };

    Mat4& VECTORCALL operator*=(const Mat4 other);

    Mat4& VECTORCALL operator+=(const Mat4 other);

    Mat4& VECTORCALL operator-=(const Mat4 other);

    Mat4& operator*=(float k);
    Mat4& operator/=(float k);

    operator Matrix4<float>() const;

    friend Mat4 VECTORCALL operator*(float, const Mat4);
};

inline void VECTORCALL Mat4Cpy(const Mat4 src, float* dst)
{
    _mm_storeu_ps(dst, src.rows[0]);
    _mm_storeu_ps(dst + 4, src.rows[1]);
    _mm_storeu_ps(dst + 8, src.rows[2]);
    _mm_storeu_ps(dst + 12, src.rows[3]);
}

inline Mat4::operator Matrix4<float>() const
{
    Matrix4<float> ret;
    Mat4Cpy(*this, ret.data);
    return ret;
}

Mat4 VECTORCALL Transpose(const Mat4 m);

Mat4 VECTORCALL Mult(const Mat4 m1, const Mat4& m2);
Vec4 VECTORCALL Mult(const Vec4 v, const Mat4 m);
Point3 VECTORCALL Mult(const Point3 point, const Mat4 m);
Dir3 VECTORCALL Mult(const Dir3, const Mat4 m);

Mat4 VECTORCALL SRTInverse(const Mat4 m);

Mat4 VECTORCALL RTInverse(const Mat4 m);

Mat4 VECTORCALL InverseProjection(const Mat4 m);

inline Mat4 Mat4::Identity()
{
    return Mat4{1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
}

inline Mat4 Mat4::Scale(float x, float y, float z)
{
    return Mat4{x,    0.0f, 0.0f, 0.0f, 0.0f, y,    0.0f, 0.0f,
                0.0f, 0.0f, z,    0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
}

inline Mat4 Mat4::Translate(float x, float y, float z)
{
    return Mat4{1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 1.0f, 0.0f, x,    y,    z,    1.0f};
}

inline Mat4 Mat4::RotateX(float theta)
{
    const float c = Cos(theta);
    const float s = Sin(theta);
    return Mat4{1.0f, 0.0f, 0.0f, 0.0f, 0.0f, c,    s,    0.0f,
                0.0f, -s,   c,    0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
}

inline Mat4 Mat4::RotateY(float theta)
{
    const float c = Cos(theta);
    const float s = Sin(theta);
    return Mat4{c, 0.0f, -s, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
                s, 0.0f, c,  0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
}

inline Mat4 Mat4::RotateZ(float theta)
{
    const float c = Cos(theta);
    const float s = Sin(theta);
    return Mat4{c,    s,    0.0f, 0.0f, -s,   c,    0.0f, 0.0f,
                0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
}

// There's probably a better way to do this involving SIMD but I cba
inline Mat4 VECTORCALL Mat4::QuaternionRotate(const Vec4 quat)
{
    alignas(16) float data[4];
    _mm_store_ps(data, quat);
    const float x = data[0];
    const float y = data[1];
    const float z = data[2];
    const float w = data[3];

    return Mat4{1.0f - 2.0f * y * y - 2.0f * z * z,
                2.0f * x * y - 2.0f * w * z,
                2.0f * x * z + 2.0f * w * y,
                0.0f,
                2.0f * x * y + 2.0f * w * z,
                1.0f - 2.0f * x * x - 2.0f * z * z,
                2.0f * y * z - 2.0f * w * x,
                0.0f,
                2.0f * x * z - 2.0f * w * y,
                2.0f * y * z + 2.0f * w * x,
                1.0f - 2.0f * x * x - 2.0f * y * y,
                0.0f,
                0.0f,
                0.0f,
                0.0f,
                1.0f};
}

inline Mat4 VECTORCALL Mat4::Reflect(const Dir3 planeNormal, float d)
{
    const __m128 v =
        _mm_mul_ps(_mm_set1_ps(-2.0f),
                   _mm_div_ps(planeNormal, Dot(planeNormal, planeNormal)));
    const __m128 nx =
        _mm_shuffle_ps(planeNormal, planeNormal, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 ny =
        _mm_shuffle_ps(planeNormal, planeNormal, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 nz =
        _mm_shuffle_ps(planeNormal, planeNormal, _MM_SHUFFLE(2, 2, 2, 2));
    const __m128 t = _mm_mul_ps(v, _mm_set1_ps(d));

    return Mat4{
        _mm_add_ps(_mm_set_ps(0.0f, 0.0f, 0.0f, 1.0f), _mm_mul_ps(v, nx)),
        _mm_add_ps(_mm_set_ps(0.0f, 0.0f, 1.0f, 0.0f), _mm_mul_ps(v, ny)),
        _mm_add_ps(_mm_set_ps(0.0f, 1.0f, 0.0f, 0.0f), _mm_mul_ps(v, nz)),
        _mm_add_ps(_mm_set_ps(1.0f, 0.0f, 0.0f, 0.0f), t)};
}

inline Mat4 VECTORCALL Mat4::RotateAxis(const Dir3 axis, float theta)
{
    const Dir3 normalized = Normalized(axis);

    const float c = Cos(theta);
    const float s = Sin(theta);
    alignas(16) float data[4];
    _mm_store_ps(data, normalized);
    const float x = data[0];
    const float y = data[1];
    const float z = data[2];
    const float t = 1.0f - c;

    return Mat4{c + t * x * x,
                t * x * y + s * z,
                t * x * z - s * y,
                0.0f,
                t * x * y - s * z,
                c + t * y * y,
                t * y * z + s * x,
                0.0f,
                t * x * z + s * y,
                t * y * z - s * x,
                c + t * z * z,
                0.0f,
                0.0f,
                0.0f,
                0.0f,
                1.0f};
}

inline Mat4 VECTORCALL Mat4::LookAt(const Point3 eye, const Point3 focus,
                                    const Dir3 up)
{
    // v suffix means vector (for simd)
    const Dir3 fv = Normalized(focus - eye);
    const Dir3 rv = Normalized(Cross(up, fv));
    const Dir3 uv = Cross(fv, rv);

    alignas(16) float f[4], r[4], u[4];
    _mm_store_ps(f, fv);
    _mm_store_ps(r, rv);
    _mm_store_ps(u, uv);

    return Mat4{r[0],
                u[0],
                f[0],
                0.0f,
                r[1],
                u[1],
                f[1],
                0.0f,
                r[2],
                u[2],
                f[2],
                0.0f,
                -DotScalar(rv, eye),
                -DotScalar(uv, eye),
                -DotScalar(fv, eye),
                1.0f};
}

inline Mat4 VECTORCALL Mat4::InvFrame(const Dir3 right, const Dir3 up,
                                      const Dir3 forward,
                                      const Point3 translation)
{
    alignas(16) float f[4], r[4], u[4];
    _mm_store_ps(f, forward);
    _mm_store_ps(r, right);
    _mm_store_ps(u, up);

    return Mat4{r[0],
                u[0],
                f[0],
                0.0f,
                r[1],
                u[1],
                f[1],
                0.0f,
                r[2],
                u[2],
                f[2],
                0.0f,
                -DotScalar(right, translation),
                -DotScalar(up, translation),
                -DotScalar(forward, translation),
                1.0f};
}

inline Mat4 VECTORCALL Mat4::Shadow(const Vec4 shadowPlane, const Vec4 light)
{
    const __m128 a = _mm_dp_ps(shadowPlane.data, light.data, 0xFF);
    const __m128 negL = -light;
    const __m128 zero = _mm_setzero_ps();

    const __m128 r1 = _mm_fmadd_ps(
        negL, _mm_shuffle_ps(shadowPlane, shadowPlane, _MM_SHUFFLE(0, 0, 0, 0)),
        _mm_blend_ps(zero, a, 0x1));
    const __m128 r2 = _mm_fmadd_ps(
        negL, _mm_shuffle_ps(shadowPlane, shadowPlane, _MM_SHUFFLE(1, 1, 1, 1)),
        _mm_blend_ps(zero, a, 0x2));
    const __m128 r3 = _mm_fmadd_ps(
        negL, _mm_shuffle_ps(shadowPlane, shadowPlane, _MM_SHUFFLE(2, 2, 2, 2)),
        _mm_blend_ps(zero, a, 0x4));
    const __m128 r4 = _mm_fmadd_ps(
        negL, _mm_shuffle_ps(shadowPlane, shadowPlane, _MM_SHUFFLE(3, 3, 3, 3)),
        _mm_blend_ps(zero, a, 0x8));
    return {r1, r2, r3, r4};
}

inline Mat4 Mat4::Projection(float vfov, float near_, float far_, float aspect)
{
    const float t1 = 1.0f / Tan(vfov * 0.5f);
    const float t2 = far_ / (far_ - near_);
    return Mat4{t1 / aspect, 0.0f, 0.0f, 0.0f, 0.0f, t1,   0.0f,        0.0f,
                0.0f,        0.0f, t2,   1.0f, 0.0f, 0.0f, -t2 * near_, 0.0f};
}

inline Mat4::Mat4(float a00, float a01, float a02, float a03, float a10,
                  float a11, float a12, float a13, float a20, float a21,
                  float a22, float a23, float a30, float a31, float a32,
                  float a33)
{
    rows[0] = Vec4(a00, a01, a02, a03);
    rows[1] = Vec4(a10, a11, a12, a13);
    rows[2] = Vec4(a20, a21, a22, a23);
    rows[3] = Vec4(a30, a31, a32, a33);
}

inline Mat4 VECTORCALL Mat4::operator*(const Mat4 other) const
{
    return Mult(*this, other);
}

inline Mat4 VECTORCALL Mat4::operator+(const Mat4 other) const
{
    return Mat4{rows[0] + other.rows[0], rows[1] + other.rows[1],
                rows[2] + other.rows[2], rows[3] + other.rows[3]};
}

inline Mat4 VECTORCALL Mat4::operator-(const Mat4 other) const
{
    return Mat4{rows[0] - other.rows[0], rows[1] - other.rows[1],
                rows[2] - other.rows[2], rows[3] - other.rows[3]};
}

inline Mat4 Mat4::operator*(float k) const
{
    return Mat4{rows[0] * k, rows[1] * k, rows[2] * k, rows[3] * k};
}

inline Mat4 Mat4::operator/(float k) const
{
    return *this * (1.0f / k);
}

inline Mat4 Mat4::operator-() const
{
    return Mat4{-rows[0], -rows[1], -rows[2], -rows[3]};
}

inline Mat4& VECTORCALL Mat4::operator*=(const Mat4 other)
{
    *this = *this * other;
    return *this;
}

inline Mat4& VECTORCALL Mat4::operator+=(const Mat4 other)
{
    *this = *this + other;
    return *this;
}

inline Mat4& VECTORCALL Mat4::operator-=(const Mat4 other)
{
    *this = *this - other;
    return *this;
}

inline Mat4& Mat4::operator*=(float k)
{
    *this = *this * k;
    return *this;
}

inline Mat4& Mat4::operator/=(float k)
{
    *this = *this / k;
    return *this;
}

inline Mat4 VECTORCALL operator*(float k, const Mat4 m)
{
    return m * k;
}

inline Mat4 VECTORCALL Transpose(const Mat4 m)
{
    __m128 tmp1 = _mm_unpacklo_ps(m.rows[0].data, m.rows[1].data);
    __m128 tmp2 = _mm_unpackhi_ps(m.rows[0].data, m.rows[1].data);
    __m128 tmp3 = _mm_unpacklo_ps(m.rows[2].data, m.rows[3].data);
    __m128 tmp4 = _mm_unpackhi_ps(m.rows[2].data, m.rows[3].data);

    return {_mm_movelh_ps(tmp1, tmp3), _mm_movehl_ps(tmp3, tmp1),
            _mm_movelh_ps(tmp2, tmp4), _mm_movehl_ps(tmp4, tmp2)};
}

inline Mat4 VECTORCALL Mult(const Mat4 m1, const Mat4& m2)
{
    Mat4 out;
    for (int i = 0; i < 4; i++)
    {
        __m128 row = m1.rows[i].data;
        __m128 x = _mm_shuffle_ps(row, row, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 y = _mm_shuffle_ps(row, row, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 z = _mm_shuffle_ps(row, row, _MM_SHUFFLE(2, 2, 2, 2));
        __m128 w = _mm_shuffle_ps(row, row, _MM_SHUFFLE(3, 3, 3, 3));

        __m128 resA =
            _mm_fmadd_ps(x, m2.rows[0].data, _mm_mul_ps(y, m2.rows[1].data));
        __m128 resB =
            _mm_fmadd_ps(z, m2.rows[2].data, _mm_mul_ps(w, m2.rows[3].data));
        out.rows[i].data = _mm_add_ps(resA, resB);
    }
    return out;
}

inline Vec4 VECTORCALL Mult(const Vec4 v, const Mat4 m)
{
    __m128 x = _mm_shuffle_ps(v.data, v.data, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(v.data, v.data, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(v.data, v.data, _MM_SHUFFLE(2, 2, 2, 2));
    __m128 w = _mm_shuffle_ps(v.data, v.data, _MM_SHUFFLE(3, 3, 3, 3));

    __m128 resA =
        _mm_fmadd_ps(x, m.rows[0].data, _mm_mul_ps(y, m.rows[1].data));
    __m128 resB =
        _mm_fmadd_ps(z, m.rows[2].data, _mm_mul_ps(w, m.rows[3].data));
    return _mm_add_ps(resA, resB);
}

inline Point3 VECTORCALL Mult(const Point3 p, const Mat4 m)
{
    __m128 x = _mm_shuffle_ps(p.data, p.data, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(p.data, p.data, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(p.data, p.data, _MM_SHUFFLE(2, 2, 2, 2));

    __m128 resA =
        _mm_fmadd_ps(x, m.rows[0].data, _mm_mul_ps(y, m.rows[1].data));
    __m128 resB = _mm_fmadd_ps(z, m.rows[2].data, m.rows[3].data);
    return _mm_add_ps(resA, resB);
}

inline Dir3 VECTORCALL Mult(const Dir3 d, const Mat4 m)
{
    __m128 x = _mm_shuffle_ps(d.data, d.data, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(d.data, d.data, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(d.data, d.data, _MM_SHUFFLE(2, 2, 2, 2));

    __m128 resA =
        _mm_fmadd_ps(x, m.rows[0].data, _mm_mul_ps(y, m.rows[1].data));
    __m128 resB = _mm_mul_ps(z, m.rows[2].data);
    return _mm_add_ps(resA, resB);
}

inline Mat4 VECTORCALL SRTInverse(const Mat4 m)
{
    __m128 xNormSq = _mm_dp_ps(m.rows[0].data, m.rows[0].data, 0x7F);
    __m128 yNormSq = _mm_dp_ps(m.rows[1].data, m.rows[1].data, 0x7F);
    __m128 zNormSq = _mm_dp_ps(m.rows[2].data, m.rows[2].data, 0x7F);

    __m128 xs = _mm_div_ps(m.rows[0].data, xNormSq);
    __m128 ys = _mm_div_ps(m.rows[1].data, yNormSq);
    __m128 zs = _mm_div_ps(m.rows[2].data, zNormSq);

    __m128 tmp1 = _mm_unpacklo_ps(xs, ys);
    __m128 tmp2 = _mm_unpackhi_ps(xs, ys);

    __m128 tDotX = _mm_dp_ps(m.rows[3].data, xs, 0x71);
    __m128 tDotY = _mm_dp_ps(m.rows[3].data, ys, 0x71);
    __m128 tDotZ = _mm_dp_ps(m.rows[3].data, zs, 0x71);

    Mat4 out;
    out.rows[0] = _mm_shuffle_ps(tmp1, zs, _MM_SHUFFLE(3, 0, 1, 0));
    out.rows[1] = _mm_shuffle_ps(tmp1, zs, _MM_SHUFFLE(3, 1, 3, 2));
    out.rows[2] = _mm_shuffle_ps(tmp2, zs, _MM_SHUFFLE(3, 2, 1, 0));
    out.rows[3] = _mm_set_ps(1.0f, -_mm_cvtss_f32(tDotZ), -_mm_cvtss_f32(tDotY),
                             -_mm_cvtss_f32(tDotX));

    return out;
}

inline Mat4 VECTORCALL RTInverse(const Mat4 m)
{
    __m128 tDotX = _mm_dp_ps(m.rows[3].data, m.rows[0].data, 0x71);
    __m128 tDotY = _mm_dp_ps(m.rows[3].data, m.rows[1].data, 0x71);
    __m128 tDotZ = _mm_dp_ps(m.rows[3].data, m.rows[2].data, 0x71);

    __m128 tmp1 = _mm_unpacklo_ps(m.rows[0].data, m.rows[1].data);
    __m128 tmp2 = _mm_unpackhi_ps(m.rows[0].data, m.rows[1].data);

    Mat4 out;
    out.rows[0].data =
        _mm_shuffle_ps(tmp1, m.rows[2].data, _MM_SHUFFLE(3, 0, 1, 0));
    out.rows[1].data =
        _mm_shuffle_ps(tmp1, m.rows[2].data, _MM_SHUFFLE(3, 1, 3, 2));
    out.rows[2].data =
        _mm_shuffle_ps(tmp2, m.rows[2].data, _MM_SHUFFLE(3, 2, 1, 0));
    out.rows[3].data = _mm_set_ps(1.0f, -_mm_cvtss_f32(tDotZ),
                                  -_mm_cvtss_f32(tDotY), -_mm_cvtss_f32(tDotX));
    return out;
}

inline Mat4 VECTORCALL InverseProjection(const Mat4 m)
{
    const float a = m.rows[0].GetX();
    const float b = m.rows[1].GetY();
    const float c = m.rows[2].GetZ();
    const float d = m.rows[3].GetZ();

    return Mat4{1.0f / a, 0.0f, 0.0f, 0.0f,     0.0f, 1.0f / b, 0.0f, 0.0f,
                0.0f,     0.0f, 0.0f, 1.0f / d, 0.0f, 0.0f,     1.0f, -c / d};
}
} // namespace Math
