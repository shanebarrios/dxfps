#include "Common.hlsli"

cbuffer QuadConstants : register(b0)
{
    uint gTex;   
};

struct VertexOut
{
    float4 position : SV_POSITION;
    float2 uv : TEXCOORD;
};

float4 PS(VertexOut vout) : SV_TARGET
{
    Texture2D tex = ResourceDescriptorHeap[gTex];
    return tex.SampleLevel(gSamplerPointWrap, vout.uv, 0.0f);
}
