#pragma pack_matrix(row_major)

#include "Graphics/ShaderShared.h"

struct VertexOut
{
    float4 posH : SV_POSITION;
    float3 posWorld : TEXCOORD0;
    float3 normal : TEXCOORD1;
    float2 uv : TEXCOORD2;
};

struct SampledState
{
    float3 specular; 
    float3 diffuse;
    float3 ambient;
    float shininess;
};

ConstantBuffer<ObjectPushConstants> gObjectConstants : register(b0);
ConstantBuffer<FrameConstants> gFrameConstants : register(b1);

SamplerState gSamplerPointWrap : register(s0);

float3 PhongLightFactor(SampledState sampleState, float3 normal, float3 toEye, float3 toLight, float3 lightSpecular, float3 lightDiffuse)
{
    float3 diffuse = sampleState.diffuse * max(dot(toLight, normal), 0.0f) * lightDiffuse;
    float3 specular = sampleState.specular * pow(max(dot(reflect(-toLight, normal), toEye), 0.0f), sampleState.shininess) * lightSpecular;

    return diffuse + specular;
}

float3 Phong(SampledState sampleState, float3 pos, float3 normal, float3 toEye)
{
    float3 color = sampleState.ambient * gFrameConstants.ambientLight.xyz;

    for (int i = 0; i < gFrameConstants.numLights; i++) 
    {
        Light light = gFrameConstants.lights[i];
        switch (light.type)
        {
            case LightType_Directional: {
                color += PhongLightFactor(sampleState, normal, toEye, -light.direction, light.specular, light.diffuse);
                break;
            }
            case LightType_Point: {
                float3 toLight = normalize(light.position - pos);
                color += PhongLightFactor(sampleState, normal, toEye, toLight, light.specular, light.diffuse);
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
    StructuredBuffer<ShaderMaterial> materials = ResourceDescriptorHeap[gFrameConstants.materialBufferIndex];
    ShaderMaterial material = materials[gObjectConstants.materialIndex];
    SampledState sampleState;
    sampleState.specular = material.specular;
    sampleState.diffuse = material.diffuse;
    sampleState.ambient = material.ambient;
    sampleState.shininess = material.shininess;

    float2 uv = material.uvScale * vout.uv;

    if (material.specularMap != INVALID_TEX_INDEX)
    {
        Texture2D tex = ResourceDescriptorHeap[material.specularMap];
        float3 samp = tex.Sample(gSamplerPointWrap, uv).xyz;
        sampleState.specular *= samp;
    }
    if (material.diffuseMap != INVALID_TEX_INDEX)
    {
        Texture2D tex = ResourceDescriptorHeap[material.diffuseMap];
        float3 samp = tex.Sample(gSamplerPointWrap, uv).xyz;
        sampleState.diffuse *= samp;
    }
    if (material.ambientMap != INVALID_TEX_INDEX)
    {
        Texture2D tex = ResourceDescriptorHeap[material.ambientMap];
        float3 samp = tex.Sample(gSamplerPointWrap, uv).xyz;
        sampleState.ambient *= samp;
    }
    if (material.shininessMap != INVALID_TEX_INDEX)
    {
        Texture2D<float> tex = ResourceDescriptorHeap[material.shininessMap];
        float samp = tex.Sample(gSamplerPointWrap, uv);
        sampleState.shininess *= samp;
    }

    float3 normal = normalize(vout.normal);
    float3 toEye = normalize(gFrameConstants.eyePos.xyz - vout.posWorld);

    float3 color = Phong(sampleState, vout.posWorld, normal, toEye);

    return float4(color, material.dissolve); 
}
