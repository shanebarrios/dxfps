#pragma once
#pragma pack_matrix(row_major)

#include "Graphics/ShaderShared.h"

#define PI 3.14159265359f

ConstantBuffer<FrameConstants> gFrameConstants : register(b1);

SamplerState gSamplerPointWrap : register(s0);
SamplerState gSamplerAnisotropicWrap : register(s1);
SamplerState gSamplerLinearClamp : register(s2);
SamplerState gSamplerPointClamp : register(s3);

struct SampledState
{
    float3 specular; 
    float3 diffuse;
    float3 ambient;
    float shininess;
};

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

float4 SampleOptional4(uint descriptorIndex, SamplerState sampler, float2 uv)
{
   if (descriptorIndex != INVALID_TEX_INDEX)
   {
       Texture2D tex = ResourceDescriptorHeap[descriptorIndex];
       return tex.Sample(sampler, uv);
   }
   return float4(1.0f, 1.0f, 1.0f, 1.0f);
}

float SampleOptional1(uint descriptorIndex, SamplerState sampler, float2 uv)
{
    if (descriptorIndex != INVALID_TEX_INDEX)
    {
        Texture2D<float> tex = ResourceDescriptorHeap[descriptorIndex];
        return tex.Sample(sampler, uv);
    }
    return 1.0f;
}

float Gaussian(float x, float sigma)
{
    return exp(-x * x / (2.0f * sigma * sigma));
}

