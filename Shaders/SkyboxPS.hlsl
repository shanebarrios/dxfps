#include "Common.hlsli"

cbuffer Constants : register(b0)
{
    uint skyboxTex;
    float exposure;
};

struct VertexOut
{
    float4 position : SV_POSITION;
    float2 uv : TEXCOORD;
};

float4 PS(VertexOut vout) : SV_Target
{
    const float2 ndc = float2(vout.uv.x * 2.0f - 1.0f, 1.0f - vout.uv.y * 2.0f);
    // TODO: Use the inverse of the view proj with translation removed instead of manually translating,
    // which is less numerically stable
    const float4 world = mul(float4(ndc, 1.0f, 1.0f), gCamera.invViewProj);
    const float3 worldPos = world.xyz / world.w;
    const float3 dir = normalize(worldPos - gCamera.eyePos.xyz);
    
    TextureCube<float4> tex = ResourceDescriptorHeap[skyboxTex];
    return float4(tex.Sample(gSamplerLinearWrap, dir).xyz * exposure, 1.0f);
}