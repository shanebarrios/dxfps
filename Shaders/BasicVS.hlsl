#include "Common.hlsli"

struct VertexOut
{
    float4 posH : SV_POSITION;
    float3 posWorld : POSITION;
    float3 normal : NORMAL;
    float2 uv : TEXCOORD;
};

ConstantBuffer<DrawArgs> gDrawArgs : register(b0);

VertexOut VS(uint vertexID : SV_VertexID, uint instanceID : SV_InstanceID)
{
    StructuredBuffer<InstanceData> instanceDataBuffer = ResourceDescriptorHeap[gDrawArgs.instanceBufferIndex];
    StructuredBuffer<ObjectData> objectDataBuffer = ResourceDescriptorHeap[gFrameConstants.objectBufferIndex];
    StructuredBuffer<Vertex> vertexBuffer = ResourceDescriptorHeap[gFrameConstants.megaVertexBufferIndex];
    StructuredBuffer<ShaderMaterial> materials = ResourceDescriptorHeap[gFrameConstants.materialBufferIndex];

    ShaderMaterial material = materials[gDrawArgs.materialIndex];

    InstanceData instance = instanceDataBuffer[gDrawArgs.firstInstanceIndex + instanceID];
    ObjectData object = objectDataBuffer[instance.objectIndex];
    Vertex vertex = vertexBuffer[vertexID];

    VertexOut vout;
    float4 posWorld = mul(float4(vertex.pos, 1.0f), object.transform);
    vout.posH = mul(posWorld, gFrameConstants.viewProj);
    vout.posWorld = posWorld.xyz;
    vout.normal = mul(vertex.normal, (float3x3) object.transform);
    vout.uv = float2(vertex.uvX, vertex.uvY) * material.uvScale + material.uvTranslate;
    return vout;
}

