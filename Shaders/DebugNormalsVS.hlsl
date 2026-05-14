#include "Common.hlsli"

struct VertexOut
{
    float3 pos : POSITION;
};

ConstantBuffer<ObjectPushConstants> gObjectConstants : register(b0);

VertexOut VS(uint vertexID : SV_VertexID)
{
    StructuredBuffer<Vertex> vertexBuffer = ResourceDescriptorHeap[gObjectConstants.vertexBufferIndex];
    Vertex vertex = vertexBuffer[vertexID];

    VertexOut vout;
    vout.pos = mul(float4(vertex.pos, 1.0f), gObjectConstants.transform).xyz;

    return vout;
}
