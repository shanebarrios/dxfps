#include "Common.hlsli"

struct VertexOut
{
    float4 posH : SV_POSITION;
    float3 posWorld : POSITION;
    float3 tangent : TANGENT;
    float3 bittangent: BITTANGENT;
    float3 normal : NORMAL;
    float2 uv : TEXCOORD;
};

ConstantBuffer<DrawArgs> gDrawArgs : register(b0);

float4 PS(VertexOut vout) : SV_TARGET
{
    StructuredBuffer<ShaderMaterial> materials = ResourceDescriptorHeap[gFrameConstants.materialBufferIndex];
    const ShaderMaterial material = materials[gDrawArgs.materialIndex];

    // This is already transposed because this will put them as column vectors
    const float3x3 tbn = float3x3(normalize(vout.tangent), normalize(vout.bittangent), normalize(vout.normal));
    float3 normal = normalize(vout.normal);

    if (material.normalTex != INVALID_TEX_INDEX)
    {
        Texture2D<float2> normalTex = ResourceDescriptorHeap[material.normalTex];
        const float2 rg = normalTex.Sample(gSamplerLinearClamp, vout.uv) * 2.0f - 1.0f;
        float3 normalSample = float3(rg, sqrt(saturate(1.0f - dot(rg, rg))));
        normal = normalize(mul(normalSample, tbn));

    }

    const float lightValue = max(dot(normal, -gFrameConstants.lights[0].direction), 0.1f);

    float4 color = material.baseColorFactors;

    if (material.baseColorTex != INVALID_TEX_INDEX)
    {
        Texture2D baseColorTex = ResourceDescriptorHeap[material.baseColorTex];
        color *= baseColorTex.Sample(gSamplerAnisotropicWrap, vout.uv);
    }

#ifdef ALPHA_TEST
    clip(color.w - material.alphaCompare);
#endif

    float3 ambient = color.xyz * gFrameConstants.ambientLight.xyz;
    
    return float4(color.xyz * lightValue * gFrameConstants.lights[0].specular + ambient, color.w); 
}
