#include "Common.hlsli"

struct VertexOut
{
    float4 posH : SV_POSITION;
    float3 posWorld : POSITION;
    float3 tangent : TANGENT;
    float3 bittangent: BITTANGENT;
    float3 normal : NORMAL;
    float2 uv : TEXCOORD;
};

ConstantBuffer<DrawArgs> gDrawArgs : register(b0);

float3 CalculateLightContribution(float3 normal, float3 lightDir, float3 lightColor, float3 surfaceColor)
{
    return max(dot(lightDir, normal), 0.0f) * lightColor * surfaceColor;
}

float CalculateShadow(float3 pos)
{
    TextureCube<float> tex = ResourceDescriptorHeap[gFrame.shadowMapIndex];
    
    const float3 lightToFrag = pos - gFrame.lights[0].position;
    const float dist = length(lightToFrag);
    
    const float3 absDir = abs(lightToFrag);
    const float viewZ = max(absDir.x, max(absDir.y, absDir.z));

    const float near = 1.0f;
    const float far = 100.0f;
    const float t = far / (far - near);
    const float depthCompare = t - (t * near) / viewZ;
    
    return tex.SampleCmpLevelZero(gSamplerComparisonLinear, lightToFrag, depthCompare);
}

float3 CalculateLit(float3 normal, float3 pos, float3 albedo)
{
    float3 color = 0.0f;
    
    for (uint i = 0; i < gFrame.numLights; i++)
    {
        Light light = gFrame.lights[i];
        switch (light.type)
        {
            case LightType_Directional:
                color += CalculateLightContribution(normal, -light.direction, light.color, albedo);
                break;
            case LightType_Point:{
                    const float dist = distance(pos, light.position);
                    const float attenuation = 1.0f / (dist * dist + 0.1f);
                    float3 raw = CalculateLightContribution(normal, normalize(light.position - pos), light.color * attenuation, albedo);
                    float shadow = CalculateShadow(pos);
                    color += raw * shadow;
                }
                break;
            default:
                break;
        }
    }
    return color;
}

float4 PS(VertexOut vout) : SV_TARGET
{
    StructuredBuffer<ShaderMaterial> materials = ResourceDescriptorHeap[gFrame.materialBufferIndex];
    const ShaderMaterial material = materials[gDrawArgs.materialIndex];
 
    float4 albedo = material.baseColorFactors * SampleOptional4(material.baseColorTex, gSamplerAnisotropicWrap, vout.uv);
    
#ifdef ALPHA_TEST
     clip(albedo.w - material.alphaCompare);
#endif
    
    // This is already transposed because this will put them as column vectors
    const float3x3 tbn = float3x3(normalize(vout.tangent), normalize(vout.bittangent), normalize(vout.normal));
    float3 normal = normalize(vout.normal);
 
    if (material.normalTex != INVALID_TEX_INDEX)
    {
        Texture2D<float2> normalTex = ResourceDescriptorHeap[material.normalTex];
        const float2 rg = normalTex.Sample(gSamplerLinearWrap, vout.uv) * 2.0f - 1.0f;
        float3 normalSample = float3(rg, sqrt(saturate(1.0f - dot(rg, rg))));
        normal = normalize(mul(normalSample, tbn));
    }
 
    float3 color = albedo.xyz * gFrame.ambientLight.xyz;
    color += CalculateLit(normal, vout.posWorld, albedo.xyz);
    // float3 color = CalculateLit(normal, vout.posWorld, albedo.xyz);
     
    return float4(color, albedo.a);
}
