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

float HeightPartialX(float x, float z)
{
    return 0.03f * z * cos(0.1f * x) + 0.3f * cos(0.1f * z);
}

float HeightPartialZ(float x, float z)
{
    return 0.3f * sin(0.1f * x) - 0.03f * x * sin(0.1f * z);
}

float3 GetNormal(float3 pos)
{
    return float3(-HeightPartialX(pos.x, pos.z), 1.0f, -HeightPartialZ(pos.x, pos.z));
}

float HeightFun(float x, float z)
{
    return 0.3f * z * sin(0.1f * x) + 0.3f * x * cos(0.1f * z);
}


[domain("quad")]
DomainOut DS(PatchTess tess, float2 uv : SV_DomainLocation, const OutputPatch<HullOut, 4> quad)
{
    DomainOut dout;

    const float3 pos = lerp(
        lerp(quad[0].posWorld, quad[1].posWorld, uv.x),
        lerp(quad[2].posWorld, quad[3].posWorld, uv.x),
        uv.y);

    float4 posWorld = mul(float4(pos, 1.0f), gObjectConstants.transform);
    posWorld.y = HeightFun(posWorld.x, posWorld.z);
    dout.posH = mul(posWorld, gFrameConstants.viewProj);
    dout.posWorld = posWorld.xyz;
    dout.normal = GetNormal(posWorld.xyz);
    StructuredBuffer<ShaderMaterial> materials = ResourceDescriptorHeap[gFrameConstants.materialBufferIndex];
    ShaderMaterial material = materials[gObjectConstants.materialIndex];
    dout.uv = uv * material.uvScale + material.uvTranslate;

    return dout;
}

