#include "MatrixMath.h"
#include <stdio.h>
#include <intrin.h>

volatile Math::Mat4* sink;

int main()
{
    Math::Mat4 m = Math::Mat4Translate(8.0f, -2.0f, 0.0f) *
                   Math::Mat4RotateX(-13.2f) *
                   Math::Mat4Scale(18.0f, -2.3f, 1.2f);
    Math::Mat4 inv = m;
    sink = &inv;

    constexpr int N = 1'000'000;

    _mm_lfence();
    unsigned long long start = __rdtsc();
    for (int i = 0; i < N; i++)
    {
        inv = Math::SRTInverse(m);
        *sink;
    }
    _mm_lfence();
    unsigned long long end = __rdtsc();

    Math::Mat4 prod = m * inv;
    printf("Average: %lld cycles\n", (end - start) / N);
}
