#pragma once
#pragma pack_matrix(row_major)

#include "../Source/Graphics/ShaderShared.h"

#define PI 3.14159265359f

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

