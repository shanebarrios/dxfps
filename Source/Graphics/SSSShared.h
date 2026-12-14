#pragma once
#ifdef __cplusplus
#include "Lib/Math.h"
#include "Lib/Types.h"
#define float2 Float2
#define float3 Float3
#define uint u32
#define MARK_CONST inline constexpr
#else
#define MARK_CONST static const
#endif

namespace SSS
{
// TODO: Inconsistent naming convention between C++ and HLSL --
// PascalCase for constants in C++ but SCREAMING_CASE in HLSL
MARK_CONST float S = 9.9f;
MARK_CONST float3 SigmaN = {0.22f, 0.07f, 0.07f};
MARK_CONST float3 SigmaF = {1.0f, 0.3f, 0.15f};
MARK_CONST float W = 0.65f;
MARK_CONST float W1 = W;
MARK_CONST float W2 = 1.0f - W;
MARK_CONST float KernelRadiusWorld = 30.0f;

struct Constants
{
    uint diffuseTex;
    uint depthTex;
    uint outputTex;
    uint kernelBuffer;
    float2 dir;
    uint pad0;
    uint pad1;
    float3 sigmaMax;
};
} // namespace SSS

#ifdef __cplusplus
#undef float2
#undef float3
#undef uint
#endif

#undef MARK_CONST