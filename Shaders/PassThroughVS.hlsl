#include "Common.hlsli"

ConstantBuffer<DrawArgs> gDrawArgs : register(b0);

struct VertexOut
{
    float4 posH : SV_Position;
#ifdef PASS_UV 
    float2 uv : TEXCOORD;
#endif
};

VertexOut VS(uint vertexID : SV_VertexID, uint instanceID : SV_InstanceID)
{
    StructuredBuffer<InstanceData> instanceDataBuffer = ResourceDescriptorHeap[gDrawArgs.instanceBufferIndex];
    StructuredBuffer<ObjectData> objectDataBuffer = ResourceDescriptorHeap[gFrame.objectBufferIndex];
    const InstanceData instance = instanceDataBuffer[gDrawArgs.firstInstanceIndex + instanceID];
    const ObjectData object = objectDataBuffer[instance.objectIndex];

    Buffer<float3> positions = ResourceDescriptorHeap[object.vertexBufferIndices.x];
    const float4 posWorld = mul(float4(positions[vertexID], 1.0f), object.transform);
    VertexOut vout;
    vout.posH = mul(posWorld, gCamera.viewProj);
    
#ifdef PASS_UV
    Buffer<float2> uvs = ResourceDescriptorHeap[object.vertexBufferIndices.w];
    vout.uv = uvs[vertexID];
#endif

    return vout;
}
