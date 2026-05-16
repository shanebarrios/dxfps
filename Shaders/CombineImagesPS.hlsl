#include "Common.hlsli"

struct VertexOut
{
    float4 position : SV_POSITION;
    float2 uv : TEXCOORD0;
};

cbuffer CombineConstants : register(b0)
{
    uint gTex1;
    uint gTex2;
};

float4 PS(VertexOut vout) : SV_TARGET
{
    Texture2D tex1 = ResourceDescriptorHeap[gTex1];
    Texture2D tex2 = ResourceDescriptorHeap[gTex2];

    return tex1.SampleLevel(gSamplerPointClamp, vout.uv, 0.0f) * tex2.SampleLevel(gSamplerPointClamp, vout.uv, 0.0f);
}
