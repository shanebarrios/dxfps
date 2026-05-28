#include "Common.hlsli"

struct VertexOut
{
    float4 posH : SV_Position;
    float2 uv : TEXCOORD;
};

ConstantBuffer<DrawArgs> gDrawArgs : register(b0);

void PS(VertexOut vout)
{
    StructuredBuffer<ShaderMaterial> materials = ResourceDescriptorHeap[gFrame.materialBufferIndex];
    const ShaderMaterial material = materials[gDrawArgs.materialIndex];
    
    const float alpha = material.baseColorFactors.a * SampleOptional4(material.baseColorTex, gSamplerAnisotropicWrap, vout.uv).a;
    clip(alpha - material.alphaCompare);
}
