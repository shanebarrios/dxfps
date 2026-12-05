#pragma once

#include "Lib/Array.h"
#include "Lib/Math.h"
#include "Lib/Span.h"

namespace Math
{
struct AABB
{
    Point3 min;
    Point3 max;

    AABB() : min{Point3::Repeat(Inf)}, max{Point3::Repeat(NegInf)} {}

    AABB(Point3 min_, Point3 max_) : min{min_}, max{max_} {}

    static AABB FromPoints(Span<const Point3> points)
    {
        AABB bb{};
        for (const auto& p : points)
        {
            bb.Expand(p);
        }
        return bb;
    }

    void Expand(Math::Point3 point)
    {
        min = _mm_min_ps(min, point);
        max = _mm_max_ps(max, point);
    }

    void Merge(const AABB& other)
    {
        min = _mm_min_ps(min, other.min);
        max = _mm_max_ps(max, other.max);
    }

    bool32 IsDegenerate() const
    {
        const __m128 ge = _mm_cmpgt_ps(min, max);
        const int mask = _mm_movemask_ps(ge) & 0x7;
        return mask != 0;
    }

    Point3 GetCenter() const
    {
        return (Math::Vec4{min} + Math::Vec4{max}) * 0.5f;
    }
};

struct Plane
{
    Vec4 coeffs;
};

struct Frustum
{
    // Left, right, bottom, top, near, far
    // Point inward
    Array<Plane, 6> planes{};

    static Frustum VECTORCALL FromViewProj(const Mat4 viewProj)
    {
        const Mat4 a = Transpose(viewProj);

        Array<Vec4, 6> equations{};
        equations[0] = a.rows[0] + a.rows[3];
        equations[1] = a.rows[3] - a.rows[0];
        equations[2] = a.rows[1] + a.rows[3];
        equations[3] = a.rows[3] - a.rows[1];
        equations[4] = a.rows[2];
        equations[5] = a.rows[3] - a.rows[2];

        Frustum f{};
        size_t i = 0;
        for (const Vec4& v : equations)
        {
            const float invMag = RSqrt(NormSqScalar(Dir3{v}));
            const Vec4 normalized = v * invMag;
            f.planes[i] = Plane{normalized};
            i++;
        }

        return f;
    }
};

inline bool32 Intersects(const AABB& a, const AABB& b)
{
    const __m128 le = _mm_cmple_ps(a.min, b.max);
    const __m128 ge = _mm_cmpge_ps(a.max, b.min);
    const __m128 combined = _mm_and_ps(le, ge);
    const int mask = _mm_movemask_ps(combined) & 0x7;
    return mask == 0x7;
}

inline bool32 Intersects(const Frustum& f, const AABB& a)
{
    const __m128 zero = _mm_setzero_ps();

    for (const Plane& plane : f.planes)
    {
        const __m128 mask = _mm_cmpge_ps(plane.coeffs, zero);
        // NOTE: a.min and a.max should have w component of 1, which is why this
        // works
        const __m128 q = _mm_blendv_ps(a.min, a.max, mask);
        ASSERT(_mm_cvtss_f32(_mm_shuffle_ps(a.min, a.min,
                                            _MM_SHUFFLE(3, 3, 3, 3))) == 1.0f);
        ASSERT(_mm_cvtss_f32(_mm_shuffle_ps(a.max, a.max,
                                            _MM_SHUFFLE(3, 3, 3, 3))) == 1.0f);
        const float signDistQ = _mm_cvtss_f32(_mm_dp_ps(q, plane.coeffs, 0xFF));
        if (signDistQ < 0.0f)
            return false;
    }
    return true;
}

inline bool32 Intersects(const AABB& a, const Frustum& f)
{
    return Intersects(f, a);
}

inline AABB TransformAABB(const AABB& a, const Mat4& transform)
{
    const Dir3 extents = (a.max - a.min) * 0.5f;

    const Point3 transformedCenter = Math::Mult(a.GetCenter(), transform);
    const __m128 mask = _mm_castsi128_ps(_mm_set1_epi32(~(1 << 31)));
    const Math::Mat4 m = Math::Transpose(transform);

    const auto getExtent = [&](size_t index) {
        return _mm_cvtss_f32(
            _mm_dp_ps(_mm_and_ps(m.rows[index], mask), extents, 0x7F));
    };

    const Dir3 transformedExtents{getExtent(0), getExtent(1), getExtent(2)};

    return {transformedCenter - transformedExtents,
            transformedCenter + transformedExtents};
}

} // namespace Math
