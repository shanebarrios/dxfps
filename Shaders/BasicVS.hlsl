#include "Common.hlsli"

struct VertexOut
{
    float4 posH : SV_POSITION;
    float3 posWorld : POSITION;
    float3 normal : NORMAL;
    float2 uv : TEXCOORD;
};

ConstantBuffer<ObjectPushConstants> gObjectConstants : register(b0);

VertexOut VS(uint vertexID : SV_VertexID)
{
    StructuredBuffer<Vertex> vertexBuffer = ResourceDescriptorHeap[gObjectConstants.vertexBufferIndex];
    Vertex vertex = vertexBuffer[vertexID];

    StructuredBuffer<ShaderMaterial> materials = ResourceDescriptorHeap[gFrameConstants.materialBufferIndex];
    ShaderMaterial material = materials[gObjectConstants.materialIndex];

    VertexOut vout;
    float4 posWorld = mul(float4(vertex.pos, 1.0f), gObjectConstants.transform);
    vout.posH = mul(posWorld, gFrameConstants.viewProj);
    vout.posWorld = posWorld.xyz;
    vout.normal = mul(vertex.normal, (float3x3) gObjectConstants.transform);
    vout.uv = float2(vertex.uvX, vertex.uvY) * material.uvScale + material.uvTranslate;
    return vout;
}

