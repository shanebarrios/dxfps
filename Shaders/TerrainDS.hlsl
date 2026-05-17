#include "Common.hlsli"

struct HullOut
{
    float3 posWorld : POSITION;
};

struct DomainOut
{
    float4 posH : SV_POSITION;
    float3 posWorld : POSITION;
    float3 normal : NORMAL;
    float2 uv : TEXCOORD;
};

struct PatchTess
{
    float edgeTess[4] : SV_TessFactor;
    float insideTess[2] : SV_InsideTessFactor;
};

ConstantBuffer<ObjectPushConstants> gObjectConstants : register(b0);

[domain("quad")]
DomainOut DS(PatchTess tess, float2 uv : SV_DomainLocation, const OutputPatch<HullOut, 4> quad)
{
    DomainOut dout;

    const float3 pos = lerp(
        lerp(quad[0].posWorld, quad[1].posWorld, uv.x),
        lerp(quad[2].posWorld, quad[3].posWorld, uv.x),
        uv.y);

    float4 posWorld = mul(float4(pos, 1.0f), gObjectConstants.transform);
    dout.posH = mul(posWorld, gFrameConstants.viewProj);
    dout.posWorld = posWorld.xyz;
    dout.normal = float3(0.0f, 1.0f, 0.0f);
    dout.uv = uv;

    return dout;
}

