#pragma once
#pragma pack_matrix(row_major)

#include "../Source/Graphics/ShaderShared.h"

static const float PI = 3.14159265359f;
static const float SQRT2 = 1.41421356237f;

ConstantBuffer<CameraConstants> gCamera : register(b1);
ConstantBuffer<FrameConstants> gFrame : register(b2);

SamplerState gSamplerPointWrap : register(s0);
SamplerState gSamplerAnisotropicWrap : register(s1);
SamplerState gSamplerLinearClamp : register(s2);
SamplerState gSamplerPointClamp : register(s3);
SamplerState gSamplerLinearWrap : register(s4);
SamplerComparisonState gSamplerComparisonLinear : register(s5);

float4 SampleOptional4(uint descriptorIndex, SamplerState sampler_, float2 uv)
{
    [branch]
    if (descriptorIndex != INVALID_TEX_INDEX)
    {
        Texture2D tex = ResourceDescriptorHeap[descriptorIndex];
        return tex.Sample(sampler_, uv);
    }
    return float4(1.0f, 1.0f, 1.0f, 1.0f);
}

float SampleOptional1(uint descriptorIndex, SamplerState sampler_, float2 uv)
{
    [branch]
    if (descriptorIndex != INVALID_TEX_INDEX)
    {
        Texture2D<float> tex = ResourceDescriptorHeap[descriptorIndex];
        return tex.Sample(sampler_, uv);
    }
    return 1.0f;
}

float Gaussian(float x, float sigma)
{
    return exp(-x * x / (2.0f * sigma * sigma));
}

float Square(float x)
{
    return x * x;
}

static const int SH_BASIS_COUNT = 9;
// https://graphics.stanford.edu/papers/envmap/envmap.pdf
void SHBasis(float3 d, out float Y[SH_BASIS_COUNT])
{
    Y[0] = 0.282095;
    Y[1] = 0.488603 * d.y;
    Y[2] = 0.488603 * d.z;
    Y[3] = 0.488603 * d.x;
    Y[4] = 1.092548 * d.x * d.y;
    Y[5] = 1.092548 * d.y * d.z;
    Y[6] = 0.315392 * (3 * d.z * d.z - 1);
    Y[7] = 1.092548 * d.x * d.z;
    Y[8] = 0.546274 * (d.x * d.x - d.y * d.y);
}