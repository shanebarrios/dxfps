#include <immintrin.h>
#include <cmath>

#if defined(_MSC_VER)
#define VECTORCALL __vectorcall
#else
#define VECTORCALL
#endif

// TODO: Lookup minmax polynomial approximation for trig functions

namespace Math
{

template <typename T, size_t N, size_t M>
struct Matrix;

template <typename T, size_t N>
using SquareMatrix = Matrix<T, N, N>;

using Float4x4 = SquareMatrix<float, 4>;
using Float3x3 = SquareMatrix<float, 3>;

struct Float3;
struct Float4;

struct alignas(16) Vec4
{
    __m128 data;

    static Vec4 Zero();

    static Vec4 Repeat(float k);

    Vec4() = default;
    Vec4(__m128 _data) : data{_data} {}
    Vec4(float x, float y, float z, float w) : data{_mm_set_ps(w, z, y, x)} {}
    explicit Vec4(const Float3& v, float w);
    explicit Vec4(const Float4& v);

    Vec4 VECTORCALL operator*(const Vec4 other) const;

    Vec4 VECTORCALL operator+(const Vec4 other) const;

    Vec4 VECTORCALL operator-(const Vec4 other) const;

    Vec4 operator*(float k) const;

    Vec4 operator/(float k) const;

    Vec4 operator-() const;

    Vec4 operator+() const { return *this; }

    Vec4& VECTORCALL operator*=(const Vec4 other);

    Vec4& VECTORCALL operator+=(const Vec4 other);

    Vec4& VECTORCALL operator-=(const Vec4 other);

    Vec4& operator*=(float k);
    Vec4& operator/=(float k);

    friend Vec4 VECTORCALL operator*(float, const Vec4);

    operator __m128() const { return data; }
};

struct alignas(16) Mat4
{
    __m128 rows[4];

    static Mat4 Identity();

    static Mat4 Scale(float x, float y, float z);

    static Mat4 Translate(float x, float y, float z);

    static Mat4 RotateX(float theta);

    static Mat4 RotateY(float theta);

    static Mat4 RotateZ(float theta);

    static Mat4 VECTORCALL RotateAxis(const Vec4 axis, float theta);

    static Mat4 Projection(float vfov, float near, float far, float aspect);

    Mat4() = default;
    Mat4(float a00, float a01, float a02, float a03, float a10, float a11,
         float a12, float a13, float a20, float a21, float a22, float a23,
         float a30, float a31, float a32, float a33);

    constexpr Mat4(__m128 v1, __m128 v2, __m128 v3, __m128 v4)
        : rows{v1, v2, v3, v4}
    {
    }

    explicit Mat4(const Float3x3& m);
    explicit Mat4(const Float4x4& m);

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

    friend Mat4 VECTORCALL operator*(float, const Mat4);
};

struct Float3
{
    float x;
    float y;
    float z;

    constexpr Float3(float _x, float _y, float _z) : x{_x}, y{_y}, z{_z} {}

    explicit Float3(const Vec4 v)
    {
        alignas(16) float buf[4];
        _mm_store_ps(buf, v);
        x = buf[0];
        y = buf[1];
        z = buf[2];
    }
};

struct Float4
{
    float x;
    float y;
    float z;
    float w;

    constexpr Float4(float _x, float _y, float _z, float _w)
        : x{_x}, y{_y}, z{_z}, w{_w}
    {
    }

    explicit Float4(const Vec4 v)
    {
        _mm_storeu_ps(reinterpret_cast<float*>(this), v);
    }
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

    explicit Matrix(const Mat4 m)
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

Mat4 VECTORCALL Mat4Transpose(const Mat4 m);

Mat4 VECTORCALL Mat4Transpose3x3(const Mat4 m);

Mat4 VECTORCALL Mat4Multiply(const Mat4 m1, const Mat4& m2);

Mat4 VECTORCALL Mat4Inverse(const Mat4 m);

// NOTE: `m` must be of the form Scale * Rotation * Translation
Mat4 VECTORCALL SRTInverse(const Mat4 m);

// NOTE: `m` must be of the form Rotation * Translation
Mat4 VECTORCALL RTInverse(const Mat4 m);

Vec4 VECTORCALL Vec3Dot(const Vec4 v1, const Vec4 v2);

Vec4 VECTORCALL Vec3Normalized(const Vec4 v);

Vec4 VECTORCALL Vec4Cross(const Vec4 v1, const Vec4 v2);

Vec4 VECTORCALL Vec4Transform(const Vec4 v, const Mat4 m);

Vec4 VECTORCALL Point3Transform(const Vec4 p, const Mat4 m);

Vec4 VECTORCALL Dir3Transform(const Vec4 v, const Mat4 m);

// -----  definitions ------

inline Mat4 Mat4::Identity()
{
    // clang-format off
    return Mat4{1.0f, 0.0f, 0.0f, 0.0f, 
                0.0f, 1.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 1.0f, 0.0f, 
                0.0f, 0.0f, 0.0f, 1.0f};
    // clang-format on
}

inline Mat4 Mat4::Scale(float x, float y, float z)
{
    // clang-format off
    return Mat4{x,    0.0f, 0.0f, 0.0f, 
                0.0f, y   , 0.0f, 0.0f,
                0.0f, 0.0f, z   , 0.0f, 
                0.0f, 0.0f, 0.0f, 1.0f};
    // clang-format on
}

inline Mat4 Mat4::Translate(float x, float y, float z)
{
    // clang-format off
    return Mat4{1.0f, 0.0f, 0.0f, 0.0f, 
                0.0f, 1.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 1.0f, 0.0f, 
                x   , y   , z   , 1.0f};
    // clang-format on
}

inline Mat4 Mat4::RotateX(float theta)
{
    const float c = std::cosf(theta);
    const float s = std::sinf(theta);
    // clang-format off
    return Mat4{1.0f, 0.0f, 0.0f, 0.0f, 
                0.0f, c   , s   , 0.0f,
                0.0f, -s  , c   , 0.0f, 
                0.0f, 0.0f, 0.0f, 1.0f};
    // clang-format on
}

inline Mat4 Mat4::RotateY(float theta)
{
    const float c = std::cosf(theta);
    const float s = std::sinf(theta);
    // clang-format off
    return Mat4{c   , 0.0f, -s  , 0.0f, 
                0.0f, 1.0f, 0.0f, 0.0f,
                s   , 0.0f, c   , 0.0f, 
                0.0f, 0.0f, 0.0f, 1.0f};
    // clang-format on
}

inline Mat4 Mat4::RotateZ(float theta)
{
    const float c = std::cosf(theta);
    const float s = std::sinf(theta);
    // clang-format off
    return Mat4{c   , s  ,  0.0f, 0.0f, 
                -s  , c  ,  0.0f, 0.0f,
                0.0f, 0.0f, 1.0f, 0.0f, 
                0.0f, 0.0f, 0.0f, 1.0f};
    // clang-format on
}

inline Mat4 VECTORCALL Mat4::RotateAxis(const Vec4 axis, float theta)
{
    const Vec4 normalized = Vec3Normalized(axis);

    const float c = std::cosf(theta);
    const float s = std::sinf(theta);
    alignas(16) float data[4];
    _mm_store_ps(data, normalized);
    const float x = data[0];
    const float y = data[1];
    const float z = data[2];
    const float t = 1.0f - c;

    // clang-format off
    return Mat4{c + t*x*x  , t*x*y + s*z, t*x*z - s*y, 0.0f,
                t*x*y - s*z, c + t*y*y  , t*y*z + s*x, 0.0f,
                t*x*z + s*y, t*y*z - s*x, c + t*z*z  , 0.0f,
                0.0f,        0.0f       , 0.0f       , 1.0f};
    // clang-format on
}

inline Mat4 Mat4::Projection(float vfov, float near, float far, float aspect)
{
    const float t1 = 1.0f / std::tanf(vfov * 0.5f);
    const float t2 = far / (far - near);
    // clang-format off
    return Mat4 {t1 / aspect, 0.0f, 0.0f      , 0.0f,
                 0.0f       , t1  , 0.0f      , 0.0f,
                 0.0f       , 0.0f, t2        , 1.0f,
                 0.0f       , 0.0f, -t2 * near, 0.0f};
    // clang-format on
}

inline Vec4 Vec4::Zero()
{
    return _mm_setzero_ps();
}

inline Vec4 Vec4::Repeat(float k)
{
    return _mm_set1_ps(k);
}

inline Vec4 VECTORCALL Vec3Dot(const Vec4 v1, const Vec4 v2)
{
    return _mm_dp_ps(v1, v2, 0x7F);
}

inline Vec4 VECTORCALL Vec3Normalized(const Vec4 v)
{
    __m128 normSq = _mm_dp_ps(v, v, 0x7F);
    __m128 norm = _mm_sqrt_ps(normSq);
    return _mm_div_ps(v, norm);
}

inline Vec4 VECTORCALL Vec4Cross(const Vec4 v1, const Vec4 v2)
{
    __m128 tmp1 = _mm_shuffle_ps(v1, v1, _MM_SHUFFLE(3, 0, 2, 1));
    __m128 tmp2 = _mm_shuffle_ps(v1, v1, _MM_SHUFFLE(3, 1, 0, 2));
    __m128 tmp3 = _mm_shuffle_ps(v2, v2, _MM_SHUFFLE(3, 1, 0, 2));
    __m128 tmp4 = _mm_shuffle_ps(v2, v2, _MM_SHUFFLE(3, 0, 2, 1));

    return _mm_fmsub_ps(tmp1, tmp3, _mm_mul_ps(tmp2, tmp4));
}

inline Vec4 VECTORCALL Vec4Transform(const Vec4 v, const Mat4 m1)
{
    __m128 x = _mm_shuffle_ps(v.data, v.data, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(v.data, v.data, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(v.data, v.data, _MM_SHUFFLE(2, 2, 2, 2));
    __m128 w = _mm_shuffle_ps(v.data, v.data, _MM_SHUFFLE(3, 3, 3, 3));

    __m128 resA = _mm_fmadd_ps(x, m1.rows[0], _mm_mul_ps(y, m1.rows[1]));
    __m128 resB = _mm_fmadd_ps(z, m1.rows[2], _mm_mul_ps(w, m1.rows[3]));
    return _mm_add_ps(resA, resB);
}

inline Vec4 VECTORCALL Point3Transform(const Vec4 v, const Mat4 m1)
{
    __m128 x = _mm_shuffle_ps(v.data, v.data, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(v.data, v.data, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(v.data, v.data, _MM_SHUFFLE(2, 2, 2, 2));

    __m128 resA = _mm_fmadd_ps(x, m1.rows[0], _mm_mul_ps(y, m1.rows[1]));
    __m128 resB = _mm_fmadd_ps(z, m1.rows[2], m1.rows[3]);
    return _mm_add_ps(resA, resB);
}

inline Vec4 VECTORCALL Dir3Transform(const Vec4 v, const Mat4 m1)
{
    __m128 x = _mm_shuffle_ps(v.data, v.data, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(v.data, v.data, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(v.data, v.data, _MM_SHUFFLE(2, 2, 2, 2));

    __m128 resA = _mm_fmadd_ps(x, m1.rows[0], _mm_mul_ps(y, m1.rows[1]));
    __m128 resB = _mm_mul_ps(z, m1.rows[2]);
    return _mm_add_ps(resA, resB);
}

inline Mat4 VECTORCALL Mat4Multiply(const Mat4 m1, const Mat4& m2)
{
    Mat4 out;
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

inline Mat4 VECTORCALL Mat4Inverse(const Mat4 m)
{
    // TODO
    return {};
}

inline Mat4 VECTORCALL SRTInverse(const Mat4 m)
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
    __m128 tDotX = _mm_dp_ps(m.rows[3], m.rows[0], 0x71);
    __m128 tDotY = _mm_dp_ps(m.rows[3], m.rows[1], 0x71);
    __m128 tDotZ = _mm_dp_ps(m.rows[3], m.rows[2], 0x71);

    __m128 tmp1 = _mm_unpacklo_ps(m.rows[0], m.rows[1]);
    __m128 tmp2 = _mm_unpackhi_ps(m.rows[0], m.rows[1]);

    Mat4 out;
    out.rows[0] = _mm_shuffle_ps(tmp1, m.rows[2], _MM_SHUFFLE(3, 0, 1, 0));
    out.rows[1] = _mm_shuffle_ps(tmp1, m.rows[2], _MM_SHUFFLE(3, 1, 3, 2));
    out.rows[2] = _mm_shuffle_ps(tmp2, m.rows[2], _MM_SHUFFLE(3, 2, 1, 0));
    out.rows[3] = _mm_set_ps(1.0f, -_mm_cvtss_f32(tDotZ), -_mm_cvtss_f32(tDotY),
                             -_mm_cvtss_f32(tDotX));
    return out;
}

inline Mat4 VECTORCALL Mat4Transpose(const Mat4 m)
{
    __m128 tmp1 = _mm_unpacklo_ps(m.rows[0], m.rows[1]);
    __m128 tmp2 = _mm_unpackhi_ps(m.rows[0], m.rows[1]);
    __m128 tmp3 = _mm_unpacklo_ps(m.rows[2], m.rows[3]);
    __m128 tmp4 = _mm_unpackhi_ps(m.rows[2], m.rows[3]);

    return {_mm_movelh_ps(tmp1, tmp3), _mm_movehl_ps(tmp1, tmp3),
            _mm_movelh_ps(tmp2, tmp4), _mm_movehl_ps(tmp2, tmp4)};
}

inline Mat4 VECTORCALL Mat4Transpose3x3(const Mat4 m)
{
    __m128 tmp1 = _mm_unpacklo_ps(m.rows[0], m.rows[1]);
    __m128 tmp2 = _mm_unpackhi_ps(m.rows[0], m.rows[1]);

    return {_mm_shuffle_ps(tmp1, m.rows[2], _MM_SHUFFLE(3, 0, 1, 0)),
            _mm_shuffle_ps(tmp1, m.rows[2], _MM_SHUFFLE(3, 1, 3, 2)),
            _mm_shuffle_ps(tmp2, m.rows[2], _MM_SHUFFLE(3, 2, 1, 0)),
            m.rows[3]};
}

inline Mat4 VECTORCALL Mat4Sub(const Mat4 m1, const Mat4& m2)
{
    return Mat4{
        _mm_sub_ps(m1.rows[0], m2.rows[0]), _mm_sub_ps(m1.rows[1], m2.rows[1]),
        _mm_sub_ps(m1.rows[2], m2.rows[2]), _mm_sub_ps(m1.rows[3], m2.rows[3])};
}

inline Vec4::Vec4(const Float3& v, float w)
{
    data = _mm_set_ps(w, v.z, v.y, v.x);
}

inline Vec4::Vec4(const Float4& v)
{
    data = _mm_loadu_ps(reinterpret_cast<const float*>(&v));
}

inline Mat4::Mat4(float a00, float a01, float a02, float a03, float a10,
                  float a11, float a12, float a13, float a20, float a21,
                  float a22, float a23, float a30, float a31, float a32,
                  float a33)
{
    rows[0] = _mm_set_ps(a03, a02, a01, a00);
    rows[1] = _mm_set_ps(a13, a12, a11, a10);
    rows[2] = _mm_set_ps(a23, a22, a21, a20);
    rows[3] = _mm_set_ps(a33, a32, a31, a30);
}

inline Mat4::Mat4(const Float3x3& m)
{
    rows[0] = _mm_set_ps(0.0f, m.data[2], m.data[1], m.data[0]);
    rows[1] = _mm_set_ps(0.0f, m.data[3], m.data[4], m.data[5]);
    rows[2] = _mm_set_ps(0.0f, m.data[6], m.data[7], m.data[8]);
    rows[3] = _mm_set_ps(1.0f, 0.0f, 0.0f, 0.0f);
}

inline Mat4::Mat4(const Float4x4& m)
{
    rows[0] = _mm_loadu_ps(m.rows[0]);
    rows[1] = _mm_loadu_ps(m.rows[1]);
    rows[2] = _mm_loadu_ps(m.rows[2]);
    rows[3] = _mm_loadu_ps(m.rows[3]);
}

inline Mat4 VECTORCALL Mat4::operator*(const Mat4 other) const
{
    return Mat4Multiply(other, *this);
}

inline Mat4 VECTORCALL Mat4::operator+(const Mat4 other) const
{
    return Mat4{
        _mm_add_ps(rows[0], other.rows[0]), _mm_add_ps(rows[1], other.rows[1]),
        _mm_add_ps(rows[2], other.rows[2]), _mm_add_ps(rows[3], other.rows[3])};
}

inline Mat4 VECTORCALL Mat4::operator-(const Mat4 other) const
{
    return Mat4{
        _mm_sub_ps(rows[0], other.rows[0]), _mm_sub_ps(rows[1], other.rows[1]),
        _mm_sub_ps(rows[2], other.rows[2]), _mm_sub_ps(rows[3], other.rows[3])};
}

inline Mat4 Mat4::operator*(float k) const
{
    __m128 scale = _mm_broadcast_ss(&k);
    return Mat4{_mm_mul_ps(rows[0], scale), _mm_mul_ps(rows[1], scale),
                _mm_mul_ps(rows[2], scale), _mm_mul_ps(rows[3], scale)};
}

inline Mat4 Mat4::operator/(float k) const
{
    const float inv = 1.0 / k;
    __m128 scale = _mm_broadcast_ss(&inv);
    return Mat4{_mm_mul_ps(rows[0], scale), _mm_mul_ps(rows[1], scale),
                _mm_mul_ps(rows[2], scale), _mm_mul_ps(rows[3], scale)};
}

inline Mat4 Mat4::operator-() const
{
    __m128 zero = _mm_set1_ps(-0.0f);
    return Mat4{_mm_xor_ps(zero, rows[0]), _mm_xor_ps(zero, rows[1]),
                _mm_xor_ps(zero, rows[2]), _mm_xor_ps(zero, rows[3])};
}

inline Mat4& VECTORCALL Mat4::operator*=(const Mat4 other)
{
    *this = Mat4Multiply(*this, other);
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

inline Mat4 VECTORCALL operator*(float k, const Mat4 m)
{
    return m * k;
}

inline Vec4 VECTORCALL Vec4::operator*(const Vec4 other) const
{
    return _mm_mul_ps(data, other.data);
}

inline Vec4 VECTORCALL Vec4::operator+(const Vec4 other) const
{
    return _mm_add_ps(data, other.data);
}

inline Vec4 VECTORCALL Vec4::operator-(const Vec4 other) const
{
    return _mm_sub_ps(data, other.data);
}

inline Vec4 Vec4::operator*(float k) const
{
    return _mm_mul_ps(data, _mm_set1_ps(k));
}

inline Vec4 Vec4::operator/(float k) const
{
    return _mm_mul_ps(data, _mm_set1_ps(1.0f / k));
}

inline Vec4 Vec4::operator-() const
{
    __m128 zero = _mm_set1_ps(-0.0f);
    return _mm_xor_ps(data, zero);
}

inline Vec4& Vec4::operator*=(const Vec4 other)
{
    data = _mm_mul_ps(data, other.data);
    return *this;
}

inline Vec4& Vec4::operator+=(const Vec4 other)
{
    data = _mm_add_ps(data, other.data);
    return *this;
}

inline Vec4& Vec4::operator-=(const Vec4 other)
{
    data = _mm_sub_ps(data, other.data);
    return *this;
}

inline Vec4& Vec4::operator*=(float k)
{
    data = _mm_mul_ps(data, _mm_set1_ps(k));
    return *this;
}

inline Vec4& Vec4::operator/=(float k)
{
    data = _mm_mul_ps(data, _mm_set1_ps(1.0f / k));
    return *this;
}

inline Vec4 VECTORCALL operator*(float k, const Vec4 v)
{
    return v * k;
}

} // namespace Math
