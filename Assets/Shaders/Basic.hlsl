#pragma pack_matrix(row_major)

#include "Graphics/ShaderShared.h"

struct VertexOut
{
    float4 posH : SV_POSITION;
    float3 posWorld : TEXCOORD0;
    float3 normal : TEXCOORD1;
    float2 uv : TEXCOORD2;
};

ConstantBuffer<ObjectPushConstants> gObjectConstants : register(b0);
ConstantBuffer<FrameConstants> gFrameConstants : register(b1);

SamplerState gSamplerPointWrap : register(s0);

float3 PhongLightFactor(MaterialConstants mat, float3 normal, float3 toEye, float3 toLight, float3 lightSpecular, float3 lightDiffuse)
{
    float3 diffuse = mat.diffuse * max(dot(toLight, normal), 0.0f) * lightDiffuse;
    float3 specular = mat.specular * pow(max(dot(reflect(-toLight, normal), toEye), 0.0f), mat.shininess) * lightSpecular;

    return diffuse + specular;
}

float3 Phong(MaterialConstants mat, float3 pos, float3 normal, float3 toEye)
{
    float3 color = mat.ambient * gFrameConstants.ambientLight.xyz;

    for (int i = 0; i < gFrameConstants.numLights; i++) 
    {
        Light light = gFrameConstants.lights[i];
        switch (light.type)
        {
            case LightType_Directional: {
                color += PhongLightFactor(mat, normal, toEye, -light.direction, light.specular, light.diffuse);
                break;
            }
            case LightType_Point: {
                float3 toLight = normalize(light.position - pos);
                color += PhongLightFactor(mat, normal, toEye, toLight, light.specular, light.diffuse);
                break;
            }
            default:
                break;
        }
    }
    return color;
}


VertexOut VS(uint vertexID : SV_VertexID)
{
    StructuredBuffer<Vertex> vertexBuffer = ResourceDescriptorHeap[gObjectConstants.vertexBufferIndex];
    Vertex vertex = vertexBuffer[vertexID];

    VertexOut vout;
    float4 posWorld = mul(float4(vertex.pos, 1.0f), gObjectConstants.transform);
    vout.posH = mul(posWorld, gFrameConstants.viewProj);
    vout.posWorld = posWorld.xyz;
    vout.normal = mul(vertex.normal, (float3x3) gObjectConstants.transform);
    vout.uv = float2(vertex.uvX, vertex.uvY);
    return vout;
}

float4 PS(VertexOut vout) : SV_TARGET
{
    StructuredBuffer<MaterialConstants> materials = ResourceDescriptorHeap[gFrameConstants.materialBufferIndex];
    MaterialConstants material = materials[gObjectConstants.materialIndex];

    float3 normal = normalize(vout.normal);
    float3 toEye = normalize(gFrameConstants.eyePos.xyz - vout.posWorld);

    float3 color = Phong(material, vout.posWorld, normal, toEye);

    return float4(color, material.dissolve); 
}
