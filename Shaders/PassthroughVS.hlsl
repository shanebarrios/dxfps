#include "Common.hlsli"

struct VertexOut
{
    float3 posWorld : POSITION;
};

ConstantBuffer<ObjectPushConstants> gObjectConstants : register(b0);

VertexOut VS(uint vertexID : SV_VertexID)
{
    StructuredBuffer<float3> vertexBuffer = ResourceDescriptorHeap[gObjectConstants.vertexBufferIndex];
    float3 vertex = vertexBuffer[vertexID];

    VertexOut vout;
    vout.posWorld = vertex;
    return vout;
}
