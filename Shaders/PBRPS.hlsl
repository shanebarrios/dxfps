#include "Common.hlsli"
#include "../Source/Graphics/SSSShared.h"

struct VertexOut
{
    float4 posH : SV_POSITION;
    float3 posWorld : POSITION;
    float3 tangent : TANGENT;
    float3 bittangent: BITTANGENT;
    float3 normal : NORMAL;
    float2 uv : TEXCOORD;
};

#ifdef FORWARD_PASS
struct PixelOut
{
    float4 color : SV_TARGET0;
};
#else
struct PixelOut
{
    float4 diffuse : SV_TARGET0; // .w encodes the sss strength
    float4 specular : SV_TARGET1;
    float4 albedo : SV_TARGET2;
};
#endif

ConstantBuffer<DrawArgs> gDrawArgs : register(b0);

float SpotlightFalloff(float cosInner, float cosOuter, float cosDir)
{
    const float t = saturate((cosDir - cosOuter) / (cosInner - cosOuter));
    return t * t;
}

float3 DiffuseBRDF(float3 cDiff)
{
    return cDiff / PI;
}

float3 Transmittance(float d)
{
    const float d2 = d * d;
    // Compiler should optimize this and I don't feel like writing a static const version
    // because my C++ Float3 doesn't support multiplication
    const float3 sN = SSS::SigmaN * SSS::S;
    const float3 sF = SSS::SigmaF * SSS::S;
    return SSS::W1 * exp(-d2 / (2.0f * sN * sN)) + SSS::W2 * exp(-d2 / (2.0f * sF * sF));
}

float Thickness(float3 p, ShaderLight light)
{
    const float3 v = p - light.position;
    const float nearZ = 0.1f, farZ = 100.0f;

    float closestProjZ, viewZ;
    switch (light.type)
    {
        case LightType_Point:
        {
            TextureCube<float> tex = ResourceDescriptorHeap[light.depthTex];
            const float3 a = abs(v);
            viewZ = max(a.x, max(a.y, a.z));
            closestProjZ = tex.SampleLevel(gSamplerLinearWrap, v, 0);
        }
        break;
        case LightType_Spot:
        {
            Texture2D<float> tex = ResourceDescriptorHeap[light.depthTex];
            const float4 clipPos = mul(float4(p, 1.0f), light.matrix);
            const float2 uv = float2(0.5f, -0.5f) * clipPos.xy / clipPos.w + 0.5f;
            viewZ = clipPos.w;
            closestProjZ = tex.SampleLevel(gSamplerLinearWrap, uv, 0);
        }
        break;
        default:
            return 1e6f; 
    }
    const float closestViewZ = nearZ * farZ / (farZ - closestProjZ * (farZ - nearZ));

    return max(viewZ - closestViewZ, 0.0f);
}

float NormalDistributionGGX(float3 halfwayVector, float3 normal, float roughness)
{
    const float alpha = roughness * roughness;
    const float alphaSq = alpha * alpha;
    const float cosTheta = dot(halfwayVector, normal);
    const float tmp = (cosTheta * cosTheta * (alphaSq - 1) + 1);
    return (alphaSq) / (PI * tmp * tmp);
}

float G1Schlick(float3 normal, float3 incidentDir, float roughness)
{
    const float k = Square(roughness + 1) / 8.0f;
    const float cosTheta = max(dot(normal, incidentDir), 0.0f);
    return cosTheta / (cosTheta * (1 - k) + k);
}

float GSchlick(float3 normal, float3 viewDir, float3 lightDir, float roughness)
{
    return G1Schlick(normal, viewDir, roughness) * G1Schlick(normal, lightDir, roughness);
}

float3 Fresnel(float3 viewDir, float3 halfwayDir, float3 f0)
{
    const float cosTheta = dot(viewDir, halfwayDir); 
    return f0 + (1 - f0) * pow(2.0f, (-5.55473f * cosTheta - 6.98316f) * cosTheta);
}

float3 FresnelSchlickRoughness(float cosTheta, float3 f0, float roughness)
{
    return f0 + (max((1.0f - roughness).xxx, f0) - f0) * pow(1.0f - cosTheta, 5.0f);
}

float3 CalculateIrradiance(float3 n)
{
    float Y[9];
    SHBasis(n, Y);
    
    StructuredBuffer<float4> sh = ResourceDescriptorHeap[gFrame.shIndex];
    
    float3 result = 0;
    for (uint i = 0; i < 9; i++)
    {
        result += sh[i].rgb * Y[i];
    }
    
    return max(result, 0.0f);
}

float CalculateShadow(float3 pos, ShaderLight light)
{
    const float3 v = pos - light.position;
    const float3 a = abs(v);
    const float nearZ = 0.1f, farZ = 100.0f; // hard coded shadow projection for now
    
    switch (light.type)
    {
        case LightType_Point:
        {
            TextureCube<float> tex = ResourceDescriptorHeap[light.depthTex];

            const float viewZ = max(a.x, max(a.y, a.z));
            const float t = farZ / (farZ - nearZ);
            const float ref = t - t * nearZ / viewZ;

            return tex.SampleCmpLevelZero(gSamplerComparisonLinear, v, ref);
        }
        case LightType_Spot:
        {
            Texture2D<float> tex = ResourceDescriptorHeap[light.depthTex];
            
            const float4 transformed = mul(float4(pos, 1.0f), light.matrix);
            const float3 ndc = transformed.xyz / transformed.w;
            const float2 uv = float2(0.5f, -0.5f) * ndc.xy + 0.5f;
            
            return tex.SampleCmpLevelZero(gSamplerComparisonLinear, uv, ndc.z);
        }
        default:
            return 1.0f;
    }
}

struct RadiancePair
{
    float3 diffuse;
    float3 specular;
};

RadiancePair CalculateOutRadiance(float3 albedo, float3 pos, float3 normal, float3 viewDir, float roughness, float metal, float matF0, float sssStrength, float3 geomNormal)
{
    const float3 f0 = lerp(matF0.xxx, albedo.xyz, metal);
    
    RadiancePair result;
    result.diffuse = 0.0f;
    result.specular = 0.0f;
    
    for (uint i = 0; i < gFrame.numLights; i++)
    {
        const ShaderLight light = gFrame.lights[i];
        const float3 toLight = light.position - pos;
        const float d = length(toLight);
        const float3 lightDir = toLight / d;
        const float nDotL = max(dot(normal, lightDir), 0.0f);
    
        const float cosTheta = max(dot(-lightDir, light.direction), 0.0f);
        if (light.type == LightType_Spot && cosTheta < light.cosOuter)
            continue;
        const float3 halfwayDir = normalize(lightDir + viewDir);
        const float3 F = Fresnel(viewDir, halfwayDir, f0);
        const float3 kD = (1.0f - F) * (1.0f - metal);

        const float3 specularBRDF = F * GSchlick(normal, viewDir, lightDir, roughness) * NormalDistributionGGX(halfwayDir, normal, roughness) / (4.0f * max(dot(normal, lightDir), 0.0f) * max(dot(normal, viewDir), 0.0f) + 0.001f);
        const float3 diffuseBRDF = kD * DiffuseBRDF(1.0f); // Use 1.0f instead of actual albedo because we multiply in separate shader
    
        float attenuation = 1.0f / max(d * d, 1e-4f);
        if (light.type == LightType_Spot)
        {
            attenuation *= SpotlightFalloff(light.cosInner, light.cosOuter, cosTheta);
        }
        const float3 incidentRadiance = attenuation * light.color * PI;
    
        const float shadow = CalculateShadow(pos, light);
        const float3 factor = incidentRadiance * shadow * nDotL;
        
        result.diffuse += diffuseBRDF * factor;
        result.specular += specularBRDF * factor;
        
        if (sssStrength > 0.0f)
        {
            const float thickness = Thickness(pos - 0.005f * geomNormal, light);
            const float3 t = Transmittance(thickness * 1000.0f);
            const float back = saturate(-dot(geomNormal, lightDir));

            result.diffuse += (1.0f - metal) * DiffuseBRDF(1.0f) * incidentRadiance
                  * t * back * sssStrength;
        }
    }

   
    return result;
}

PixelOut PS(VertexOut vout, bool isFront : SV_IsFrontFace)
{
    StructuredBuffer<ShaderMaterial> materials = ResourceDescriptorHeap[gFrame.materialBufferIndex];
    const ShaderMaterial material = materials[gDrawArgs.materialIndex];
 
    float4 albedo = material.baseColorFactors * SampleOptional4(material.baseColorTex, gSamplerAnisotropicWrap, vout.uv);
    
#ifdef ALPHA_TEST
     clip(albedo.w - material.alphaCompare);
#endif

    
    // This is already transposed because this will put them as column vectors
    const float3x3 tbn = float3x3(normalize(vout.tangent), normalize(vout.bittangent), normalize(vout.normal));
    float3 geomNormal = normalize(vout.normal);
    float3 normal = geomNormal;
 
    if (material.normalTex != INVALID_TEX_INDEX)
    {
        Texture2D<float2> normalTex = ResourceDescriptorHeap[material.normalTex];
        float2 xy = normalTex.Sample(gSamplerLinearWrap, vout.uv) * 2.0f - 1.0f;
        const float z = sqrt(saturate(1.0f - dot(xy, xy)));
        const float3 scaledNormal = normalize(float3(xy, z) * float3(material.occRoughMetalNormalFactors.w, material.occRoughMetalNormalFactors.w, 1.0f));
        normal = normalize(mul(scaledNormal, tbn));
    }

    if (!isFront)
    {
        normal = -normal;
        geomNormal = -geomNormal;
    }
 
    const float3 occRoughMetalSample = SampleOptional4(material.occRoughMetalTex, gSamplerAnisotropicWrap, vout.uv).xyz;
    const float occlusion = 1.0f + material.occRoughMetalNormalFactors.x * (occRoughMetalSample.x - 1.0f);
    const float roughness = material.occRoughMetalNormalFactors.y * occRoughMetalSample.y;
    const float metal = material.occRoughMetalNormalFactors.z * occRoughMetalSample.z;
    const float3 viewDir = normalize(gCamera.eyePos.xyz - vout.posWorld);
    
    const RadiancePair radiance = CalculateOutRadiance(albedo.xyz, vout.posWorld, normal, viewDir, roughness, metal, material.f0, material.sssStrength, geomNormal);
    
    const float3 f0 = lerp(material.f0.xxx, albedo.rgb, metal);
    const float nDotV = saturate(dot(normal, viewDir));
    
    const float3 kS = FresnelSchlickRoughness(nDotV, f0, roughness);
    const float3 kD = (1.0f - kS) * (1.0f - metal);
    const float3 irradiance = CalculateIrradiance(normal);
    const float3 ambient = kD * DiffuseBRDF(1.0f) * irradiance * occlusion;
    
    PixelOut pout;
    #ifdef FORWARD_PASS
    pout.color = float4((radiance.diffuse + ambient) * albedo.rgb + radiance.specular, albedo.a);
    #else
    
    pout.diffuse = float4(radiance.diffuse + ambient, material.sssStrength);
    pout.specular = float4(radiance.specular, 1.0f);
    pout.albedo = albedo;
    #endif

    return pout;
}
