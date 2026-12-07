#include "Common.hlsli"

static const float2 POSITIONS[] = 
{
    float2(-1.0f, -1.0f),
    float2(-1.0f, 1.0f),
    float2(1.0f, -1.0f),
    float2(1.0f, 1.0f)
};

static const float2 UVS[] =
{
    float2(0.0f, 1.0f),
    float2(0.0f, 0.0f),
    float2(1.0f, 1.0f),
    float2(1.0f, 0.0f)
};

struct VertexOut
{
    float4 position : SV_POSITION;
    float2 uv : TEXCOORD0;
};

VertexOut VS(uint vertexID : SV_VertexID)
{
    VertexOut vout;
    vout.position = float4(POSITIONS[vertexID], 1.0f, 1.0f);
    vout.uv = UVS[vertexID];
    return vout;
}
