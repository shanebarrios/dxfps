#include "Common.hlsli"

struct VertexOut
{
    float4 posH : SV_POSITION;
    float3 posWorld : POSITION;
    float3 normal : NORMAL;
    float2 uv : TEXCOORD;
};

ConstantBuffer<ObjectPushConstants> gObjectConstants : register(b0);

float4 PS(VertexOut vout) : SV_TARGET
{
    StructuredBuffer<ShaderMaterial> materials = ResourceDescriptorHeap[gFrameConstants.materialBufferIndex];
    ShaderMaterial material = materials[gObjectConstants.materialIndex];
    SampledState sampleState;
    sampleState.specular = material.specular;
    sampleState.diffuse = material.diffuse;
    sampleState.ambient = material.ambient;
    sampleState.shininess = material.shininess;

    float2 uv = vout.uv;

    sampleState.specular *= SampleOptional4(material.specularMap, gSamplerAnisotropicWrap, uv).xyz;
    sampleState.diffuse *= SampleOptional4(material.diffuseMap, gSamplerAnisotropicWrap, uv).xyz;
    sampleState.ambient *= SampleOptional4(material.ambientMap, gSamplerAnisotropicWrap, uv).xyz;
    sampleState.shininess *= SampleOptional4(material.shininessMap, gSamplerAnisotropicWrap, uv).xyz;

    float3 normal = normalize(vout.normal);
    float3 toEye = normalize(gFrameConstants.eyePos.xyz - vout.posWorld);

    float3 color = Phong(sampleState, vout.posWorld, normal, toEye);

    return float4(color, material.dissolve); 
}
