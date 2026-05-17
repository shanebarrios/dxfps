#include "Common.hlsli"

struct VertexOut
{
    float3 posWorld : POSITION:
};

ConstantBuffer<ObjectPushConstants> gObjectConstants : register(b0)

VertexOut VS(uint vertexID : SV_VertexID)
{
    StructuredBuffer<Vertex> vertexBuffer = ResourceDescriptorHeap[gObjectConstants.vertexBufferIndex];
    Vertex vertex = vertexBuffer[vertexID];

    VertexOut vout;
    vout.posWorld = vertex.position;
    return vout;
}
