#pragma once

#include "Core/Common.h"
#include <DirectXMath.h>
#include <immintrin.h>

#if defined(_MSC_VER)
#define VECTORCALL __vectorcall
#else
#define VECTORCALL
#endif
namespace Math
{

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

    static Tuple3<float> FromVector(const Vec4& v);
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

    static Tuple4<float> FromVector(const Vec4& v);
    bool operator==(const Tuple4& other) const = default;
};

using Float2 = Tuple2<float>;
using Float3 = Tuple3<float>;
using Float4 = Tuple4<float>;

struct Point3;
struct Dir3;

struct alignas(16) Vec4
{
    __m128 data;

    static Vec4 Zero() { return Vec4{0.0f, 0.0f, 0.0f, 0.0f}; }

    static Vec4 Repeat(float k) { return Vec4{k, k, k, k}; }

    Vec4() = default;
    Vec4(__m128 _data) : data{_data} {}
    Vec4(float x, float y, float z, float w) : data{_mm_set_ps(w, z, y, x)} {}

    Vec4(const Dir3& dir);

    Vec4(const Point3& point);

    float GetX() const { return _mm_cvtss_f32(data); }
    float GetY() const
    {
        return _mm_cvtss_f32(
            _mm_shuffle_ps(data, data, _MM_SHUFFLE(1, 1, 1, 1)));
    }
    float GetZ() const
    {
        return _mm_cvtss_f32(
            _mm_shuffle_ps(data, data, _MM_SHUFFLE(2, 2, 2, 2)));
    }
    float GetW() const
    {
        return _mm_cvtss_f32(
            _mm_shuffle_ps(data, data, _MM_SHUFFLE(3, 3, 3, 3)));
    }

    Vec4 VECTORCALL operator*(const Vec4 other) const;

    Vec4 VECTORCALL operator/(const Vec4 other) const;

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

struct alignas(16) Point3
{
    __m128 data;

    static Point3 Zero() { return Point3(0.0f, 0.0f, 0.0f); }

    Point3() = default;
    Point3(__m128 _data) : data{_data} {}
    Point3(float x, float y, float z) : data{_mm_set_ps(1.0f, z, y, x)} {}
    explicit Point3(const Math::Float3& v)
        : data{_mm_set_ps(1.0f, v.z, v.y, v.x)}
    {
    }

    Point3(const Vec4& v) : data{v.data} {}

    float GetX() const { return _mm_cvtss_f32(data); }
    float GetY() const
    {
        return _mm_cvtss_f32(
            _mm_shuffle_ps(data, data, _MM_SHUFFLE(1, 1, 1, 1)));
    }
    float GetZ() const
    {
        return _mm_cvtss_f32(
            _mm_shuffle_ps(data, data, _MM_SHUFFLE(2, 2, 2, 2)));
    }

    Dir3 VECTORCALL operator-(const Point3 other) const;

    Point3 operator+(const Dir3& dir) const;

    Point3 operator-(const Dir3& dir) const;

    Vec4 operator*(float k) const;

    Vec4 operator/(float k) const;

    Point3& operator+=(const Dir3& dir);

    Point3& operator-=(const Dir3& dir);

    friend Vec4 VECTORCALL operator*(float k, const Point3);
    friend Point3 operator+(const Dir3& dir, const Point3& point);

    operator __m128() const { return data; }
};

struct alignas(16) Dir3
{
    __m128 data;

    static Dir3 Zero() { return Dir3{0.0f, 0.0f, 0.0f}; }

    static Dir3 Repeat(float k) { return Dir3{k, k, k}; }

    Dir3() = default;
    Dir3(__m128 _data) : data{_data} {}
    Dir3(float x, float y, float z) : data{_mm_set_ps(0.0f, z, y, x)} {}
    explicit Dir3(const Vec4 v) : data{v.data} {}
    explicit Dir3(const Float3& v) : data{_mm_set_ps(0.0f, v.z, v.y, v.x)} {}

    float GetX() const { return _mm_cvtss_f32(data); }
    float GetY() const
    {
        return _mm_cvtss_f32(
            _mm_shuffle_ps(data, data, _MM_SHUFFLE(1, 1, 1, 1)));
    }
    float GetZ() const
    {
        return _mm_cvtss_f32(
            _mm_shuffle_ps(data, data, _MM_SHUFFLE(2, 2, 2, 2)));
    }

    Dir3 VECTORCALL operator+(const Dir3 other) const;

    Dir3 VECTORCALL operator-(const Dir3 other) const;

    Dir3 operator*(float k) const;

    Dir3 operator/(float k) const;

    Dir3 operator-() const;

    Dir3 operator+() const { return *this; }

    Dir3& VECTORCALL operator+=(const Dir3 other);

    Dir3& VECTORCALL operator-=(const Dir3 other);

    Dir3& operator*=(float k);
    Dir3& operator/=(float k);

    friend Dir3 VECTORCALL operator*(float, const Dir3);

    operator __m128() const { return data; }
};

Vec4 VECTORCALL Sqrt(const Vec4 v);

Vec4 VECTORCALL Dot(const Vec4 v1, const Vec4 v2);
Vec4 VECTORCALL Dot(const Dir3 d1, const Dir3 d2);

float VECTORCALL DotScalar(const Vec4 v1, const Vec4 v2);
float VECTORCALL DotScalar(const Dir3 d1, const Dir3 d2);

Vec4 VECTORCALL Normalized(const Vec4 v);
Dir3 VECTORCALL Normalized(const Dir3 d);

Dir3 VECTORCALL Cross(const Dir3 d1, const Dir3 d2);

inline Float3 Float3::FromVector(const Vec4& v)
{
    alignas(16) float buf[4];
    _mm_store_ps(buf, v.data);

    return {buf[0], buf[1], buf[2]};
}

inline Float4 Float4::FromVector(const Vec4& v)
{
    Float4 ret;
    _mm_storeu_ps(reinterpret_cast<float*>(&ret), v.data);
    return ret;
}

inline Vec4::Vec4(const Dir3& dir) : data{dir.data} {}

inline Vec4::Vec4(const Point3& point) : data{point.data} {}

inline Vec4 VECTORCALL Vec4::operator*(const Vec4 other) const
{
    return _mm_mul_ps(data, other.data);
}

inline Vec4 VECTORCALL Vec4::operator/(const Vec4 other) const
{
    return _mm_div_ps(data, other.data);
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

inline Vec4& VECTORCALL Vec4::operator*=(const Vec4 other)
{
    *this = *this * other;
    return *this;
}

inline Vec4& VECTORCALL Vec4::operator+=(const Vec4 other)
{
    *this = *this + other;
    return *this;
}

inline Vec4& VECTORCALL Vec4::operator-=(const Vec4 other)
{
    *this = *this - other;
    return *this;
}

inline Vec4& Vec4::operator*=(float k)
{
    *this = *this * k;
    return *this;
}
inline Vec4& Vec4::operator/=(float k)
{
    *this = *this / k;
    return *this;
}

inline Vec4 VECTORCALL operator*(float k, const Vec4 v)
{
    return v * k;
}

inline Dir3 VECTORCALL Point3::operator-(const Point3 other) const
{
    return _mm_sub_ps(data, other.data);
}

inline Point3 Point3::operator+(const Dir3& dir) const
{
    return _mm_add_ps(data, dir.data);
}

inline Point3 Point3::operator-(const Dir3& dir) const
{
    return _mm_sub_ps(data, dir.data);
}

inline Vec4 Point3::operator*(float k) const
{
    return _mm_mul_ps(data, _mm_set1_ps(k));
}

inline Vec4 Point3::operator/(float k) const
{
    return _mm_mul_ps(data, _mm_set1_ps(1.0f / k));
}

inline Point3& Point3::operator+=(const Dir3& dir)
{
    *this = *this + dir;
    return *this;
}

inline Point3& Point3::operator-=(const Dir3& dir)
{
    *this = *this - dir;
    return *this;
}

inline Vec4 VECTORCALL operator*(float k, const Point3 point)
{
    return point * k;
}

inline Point3 operator+(const Dir3& dir, const Point3& point)
{
    return point + dir;
}

inline Dir3 VECTORCALL Dir3::operator+(const Dir3 other) const
{
    return _mm_add_ps(data, other.data);
}

inline Dir3 VECTORCALL Dir3::operator-(const Dir3 other) const
{
    return _mm_sub_ps(data, other.data);
}

inline Dir3 Dir3::operator*(float k) const
{
    return _mm_mul_ps(data, _mm_set1_ps(k));
}

inline Dir3 Dir3::operator/(float k) const
{
    return _mm_mul_ps(data, _mm_set1_ps(1.0f / k));
}

inline Dir3 Dir3::operator-() const
{
    __m128 zero = _mm_set1_ps(-0.0f);
    return _mm_xor_ps(data, zero);
}

inline Dir3& VECTORCALL Dir3::operator+=(const Dir3 other)
{
    *this = *this + other;
    return *this;
}

inline Dir3& VECTORCALL Dir3::operator-=(const Dir3 other)
{
    *this = *this - other;
    return *this;
}

inline Dir3& Dir3::operator*=(float k)
{
    *this = *this * k;
    return *this;
}

inline Dir3& Dir3::operator/=(float k)
{
    *this = *this / k;
    return *this;
}

inline Dir3 VECTORCALL operator*(float k, const Dir3 dir)
{
    return dir * k;
}

inline Vec4 VECTORCALL Sqrt(const Vec4 v)
{
    return _mm_sqrt_ps(v.data);
}

inline Vec4 VECTORCALL Dot(const Vec4 v1, const Vec4 v2)
{
    return _mm_dp_ps(v1, v2, 0xFF);
}

inline Vec4 VECTORCALL Dot(const Dir3 d1, const Dir3 d2)
{
    return _mm_dp_ps(d1, d2, 0x7F);
}

inline float VECTORCALL DotScalar(const Vec4 v1, const Vec4 v2)
{
    return Dot(v1, v2).GetX();
}

inline float VECTORCALL DotScalar(const Dir3 d1, const Dir3 d2)
{
    return Dot(d1, d2).GetX();
}

inline Vec4 VECTORCALL Normalized(const Vec4 v)
{
    const Vec4 normSq = Dot(v, v);
    const Vec4 norm = Sqrt(normSq);
    return v / norm;
}

inline Dir3 VECTORCALL Normalized(const Dir3 d)
{
    const Vec4 normSq = Dot(d, d);
    const Vec4 norm = Sqrt(normSq);
    return _mm_div_ps(d.data, norm.data);
}

inline Dir3 VECTORCALL Cross(const Dir3 v1, const Dir3 v2)
{
    __m128 tmp1 = _mm_shuffle_ps(v1, v1, _MM_SHUFFLE(3, 0, 2, 1));
    __m128 tmp2 = _mm_shuffle_ps(v1, v1, _MM_SHUFFLE(3, 1, 0, 2));
    __m128 tmp3 = _mm_shuffle_ps(v2, v2, _MM_SHUFFLE(3, 1, 0, 2));
    __m128 tmp4 = _mm_shuffle_ps(v2, v2, _MM_SHUFFLE(3, 0, 2, 1));

    return _mm_fmsub_ps(tmp1, tmp3, _mm_mul_ps(tmp2, tmp4));
}

} // namespace Math
