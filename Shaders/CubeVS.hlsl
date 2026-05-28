#include "Common.hlsli"

// Credit Wicked Engine
static const float4 CUBE[] =
{
 
float4(-1.0, 1.0, 1.0, 1.0),
 
float4(-1.0, -1.0, 1.0, 1.0),
 
float4(-1.0, -1.0, -1.0, 1.0),
 
float4(1.0, 1.0, 1.0, 1.0),
 
float4(1.0, -1.0, 1.0, 1.0),
 
float4(-1.0, -1.0, 1.0, 1.0),
 
float4(1.0, 1.0, -1.0, 1.0),
 
float4(1.0, -1.0, -1.0, 1.0),
 
float4(1.0, -1.0, 1.0, 1.0),
 
float4(-1.0, 1.0, -1.0, 1.0),
 
float4(-1.0, -1.0, -1.0, 1.0),
 
float4(1.0, -1.0, -1.0, 1.0),
 
float4(-1.0, -1.0, 1.0, 1.0),
 
float4(1.0, -1.0, 1.0, 1.0),
 
float4(1.0, -1.0, -1.0, 1.0),
 
float4(1.0, 1.0, 1.0, 1.0),
 
float4(-1.0, 1.0, 1.0, 1.0),
 
float4(-1.0, 1.0, -1.0, 1.0),
 
float4(-1.0, 1.0, -1.0, 1.0),
 
float4(-1.0, 1.0, 1.0, 1.0),
 
float4(-1.0, -1.0, -1.0, 1.0),
 
float4(-1.0, 1.0, 1.0, 1.0),
 
float4(1.0, 1.0, 1.0, 1.0),
 
float4(-1.0, -1.0, 1.0, 1.0),
 
float4(1.0, 1.0, 1.0, 1.0),
 
float4(1.0, 1.0, -1.0, 1.0),
 
float4(1.0, -1.0, 1.0, 1.0),
 
float4(1.0, 1.0, -1.0, 1.0),
 
float4(-1.0, 1.0, -1.0, 1.0),
 
float4(1.0, -1.0, -1.0, 1.0),
 
float4(-1.0, -1.0, -1.0, 1.0),
 
float4(-1.0, -1.0, 1.0, 1.0),
 
float4(1.0, -1.0, -1.0, 1.0),
 
float4(1.0, 1.0, -1.0, 1.0),
 
float4(1.0, 1.0, 1.0, 1.0),
 
float4(-1.0, 1.0, -1.0, 1.0),
 
};

cbuffer Constants : register(b0)
{
    float4x4 gTransform;
    float4 gColor;
}

float4 VS(uint id : SV_VertexID) : SV_Position
{
    return mul(CUBE[id], mul(gTransform, gCamera.viewProj));
}
