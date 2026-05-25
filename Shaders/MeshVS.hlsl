#include "Common.hlsli"

struct VertexOut
{
    float4 posH : SV_POSITION;
    float3 posWorld : POSITION;
    float3 tangent : TANGENT;
    float3 bittangent : BITTANGENT;
    float3 normal : NORMAL;
    float2 uv : TEXCOORD;
};

ConstantBuffer<DrawArgs> gDrawArgs : register(b0);

VertexOut VS(uint vertexID : SV_VertexID, uint instanceID : SV_InstanceID)
{
    StructuredBuffer<InstanceData> instanceDataBuffer = ResourceDescriptorHeap[gDrawArgs.instanceBufferIndex];
    StructuredBuffer<ObjectData> objectDataBuffer = ResourceDescriptorHeap[gFrameConstants.objectBufferIndex];
    const InstanceData instance = instanceDataBuffer[gDrawArgs.firstInstanceIndex + instanceID];
    const ObjectData object = objectDataBuffer[instance.objectIndex];

    Buffer<float3> positions = ResourceDescriptorHeap[object.vertexBufferIndices.x];
    Buffer<float3> normals = ResourceDescriptorHeap[object.vertexBufferIndices.y];
    Buffer<float4> tangents = ResourceDescriptorHeap[object.vertexBufferIndices.z];
    Buffer<float2> uvs = ResourceDescriptorHeap[object.vertexBufferIndices.w];

    StructuredBuffer<ShaderMaterial> materials = ResourceDescriptorHeap[gFrameConstants.materialBufferIndex];
    ShaderMaterial material = materials[gDrawArgs.materialIndex];

    const float3 pos = positions[vertexID];
    const float3 normal = normals[vertexID];
    const float2 uv = uvs[vertexID];
    const float4 tangent = tangents[vertexID];

    float3 N = normalize(mul(normal, (float3x3) object.transform));
    float3 T = normalize(mul(tangent.xyz, (float3x3) object.transform));
    float3 B = cross(T, N) * tangent.w;

    VertexOut vout;
    float4 posWorld = mul(float4(pos, 1.0f), object.transform);
    vout.posH = mul(posWorld, gFrameConstants.viewProj);
    vout.posWorld = posWorld.xyz;
    vout.normal = N;
    vout.tangent = T;
    vout.bittangent = B; 
    vout.uv = uv * material.uvScale + material.uvTranslate;
    return vout;
}
