#include "Common.hlsli" 

cbuffer Constants : register(b0)
{
    float4x4 gTransform;
    float4 gColor;
}

float4 PS() : SV_Target
{
    return gColor;
}
