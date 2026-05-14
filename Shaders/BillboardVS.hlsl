#include "Common.hlsli"

struct VertexOut
{
    float3 center : POSITION;
    float2 size : SIZE;
    uint tex : TEXTURE;
};

ConstantBuffer<ObjectPushConstants> gObjectConstants : register(b0);

VertexOut VS(uint vertexID : SV_VertexID)
{
    StructuredBuffer<BillboardVertex> vertexBuffer = ResourceDescriptorHeap[gObjectConstants.vertexBufferIndex];
    BillboardVertex vertex = vertexBuffer[vertexID];

    VertexOut vout; 
    vout.center = vertex.pos;
    vout.size = vertex.size;
    vout.tex = vertex.texIndex;

    return vout;
}
