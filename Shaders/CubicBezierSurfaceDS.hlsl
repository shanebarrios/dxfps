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

float4 BernsteinBasis(float t)
{
    const float invT = 1.0f - t;
    return float4(
        invT * invT * invT,
        3.0f * t * invT * invT,
        3.0f * t * t * invT,
        t * t * t
    );
}

float4 BernsteinBasisDeriv(float t)
{
    const float invT = 1.0f - t;  
    return float4(
        -3.0f * invT * invT,
        3.0f * invT * invT - 6.0f * t * invT,
        6.0f * t * invT - 3.0f * t * t,
        3.0f * t * t
    );
}

float3 CubicBezierSum(const OutputPatch<HullOut, 16> patch, float4 bu, float4 bv)
{
    const float3 q0 = patch[0].posWorld  * bu.x + patch[1].posWorld  * bu.y + patch[2].posWorld  * bu.z + patch[3].posWorld  * bu.w;
    const float3 q1 = patch[4].posWorld  * bu.x + patch[5].posWorld  * bu.y + patch[6].posWorld  * bu.z + patch[7].posWorld  * bu.w;
    const float3 q2 = patch[8].posWorld  * bu.x + patch[9].posWorld  * bu.y + patch[10].posWorld * bu.z + patch[11].posWorld * bu.w;
    const float3 q3 = patch[12].posWorld * bu.x + patch[13].posWorld * bu.y + patch[14].posWorld * bu.z + patch[15].posWorld * bu.w;

    return q0 * bv.x + q1 * bv.y + q2 * bv.z + q3 * bv.w;
}

ConstantBuffer<ObjectPushConstants> gObjectConstants : register(b0);

[domain("quad")]
DomainOut DS(PatchTess tess, float2 uv : SV_DomainLocation, const OutputPatch<HullOut, 16> patch)
{
    DomainOut dout;

    const float4 basisU = BernsteinBasis(uv.x);
    const float4 basisV = BernsteinBasis(uv.y);
    const float4 basisUPrime = BernsteinBasisDeriv(uv.x);
    const float4 basisVPrime = BernsteinBasisDeriv(uv.y);

    const float3 bezierPos = CubicBezierSum(patch, basisU, basisV);
    const float3 bezierPartialU = CubicBezierSum(patch, basisUPrime, basisV);
    const float3 bezierPartialV = CubicBezierSum(patch, basisU, basisVPrime);
    const float3 bezierNormal = cross(bezierPartialU, bezierPartialV);

    const float4 posWorld = mul(float4(bezierPos, 1.0f), gObjectConstants.transform);
    dout.posH = mul(posWorld, gFrameConstants.viewProj);
    dout.posWorld = posWorld.xyz;
    dout.normal =  mul(bezierNormal, (float3x3)gObjectConstants.transform);
    
    StructuredBuffer<ShaderMaterial> materials = ResourceDescriptorHeap[gFrameConstants.materialBufferIndex];
    ShaderMaterial material = materials[gObjectConstants.materialIndex];
    dout.uv = uv * material.uvScale + material.uvTranslate;

    return dout;
}
