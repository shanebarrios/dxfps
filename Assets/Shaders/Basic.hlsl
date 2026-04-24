#pragma pack_matrix(row_major)

#define MAX_LIGHTS 16

#define LIGHT_TYPE_DIRECTIONAL 0
#define LIGHT_TYPE_POINT 1

struct Light
{
    int type;
    float3 pad;
    float3 strength;
    float falloffStart;
    float3 direction;
    float falloffEnd;
    float3 position;
    float spotlightPower;
};

struct ObjectConstants
{
    float4x4 world;
    float4x4 texTransform;
};

struct FrameConstants
{
    float4x4 view;
    float4x4 invView;
    float4x4 proj;
    float4x4 invProj;
    float4x4 viewProj;
    float4x4 invViewProj;

    float4 viewPos;
    float2 renderTargetSize;
    float2 invRenderTargetSize;
    float nearZ;
    float farZ;

    float totalTime;
    float deltaTime;

    float4 ambientLight;
    Light lights[MAX_LIGHTS];
    int numLights;

    float fogStart;
    float fogRange;
    float pad0;
    float3 fogColor;
};

struct Material
{
    float4x4 texTransform;
    float4 color;
    float3 fresnelR0;
    int albedoIndex;
    float roughness;
};

struct PushConstants
{
    uint vertexIndex;
    uint objectIndex;
    uint materialIndex;
};

struct Vertex
{
    float3 pos;
    float3 normal;
    float2 uv;
};

struct VertexOut
{
    float4 posH : SV_POSITION;
    float3 posWorld : TEXCOORD0;
    float3 normal : TEXCOORD1;
    float2 uv : TEXCOORD2;
};

ConstantBuffer<PushConstants> gPush : register(b0);
ConstantBuffer<FrameConstants> gFrameConstants : register(b1);

SamplerState gSamplerPointWrap : register(s0);

float CalculateAttenuation(float distance, float falloffStart, float falloffEnd)
{
    return saturate((falloffEnd - distance) / (falloffEnd - falloffStart));
}

float3 SchlickFresnel(float3 r0, float3 normal, float3 lightDir)
{
    float cosTheta = saturate(dot(normal, lightDir));
    float t = 1.0f - cosTheta;
    return r0 + (1.0f - r0) * (t * t * t * t * t);
}

float3 BlinnPhong(float3 lightStrength, float3 lightDir, float3 normal, float3 toEye, Material mat, float3 albedo)
{
    const float m = (1.0f - mat.roughness) * 256.0f;
    float3 halfVec = normalize(toEye + lightDir);
    float cosH = saturate(dot(normal, halfVec));

    float roughnessFactor = (m + 8.0f) / 8.0f * pow(cosH, m);
    float3 fresnelFactor = SchlickFresnel(mat.fresnelR0, normal, lightDir);
    float3 specularAlbedo = roughnessFactor * fresnelFactor;
    specularAlbedo = specularAlbedo / (specularAlbedo + 1.0f);

    return (albedo + specularAlbedo) * lightStrength;
}

float3 ComputeDirectionalLight(Light light, Material material, float3 normal, float3 toEye, float3 albedo)
{
    float3 lightDir = -light.direction;
    float cosTheta = saturate(dot(normal, lightDir));
    float3 lightStrength = cosTheta * light.strength;
    return BlinnPhong(lightStrength, lightDir, normal, toEye, material, albedo);
}

float3 ComputePointLight(Light light, Material material, float3 pos, float3 normal, float3 toEye, float3 albedo)
{
    float3 lightVec = light.position - pos;
    float distance = length(lightVec);

    if (distance > light.falloffEnd)
        return 0.0f;

    float attenuation = CalculateAttenuation(distance, light.falloffStart, light.falloffEnd);
    float3 lightDir = normalize(lightVec);
    float cosTheta = saturate(dot(normal, lightDir));
    float3 lightStrength = cosTheta * attenuation * light.strength;
    return BlinnPhong(lightStrength, lightDir, normal, toEye, material, albedo);
}

VertexOut VS(uint vertexID : SV_VertexID)
{
    StructuredBuffer<Vertex> vertexBuffer = ResourceDescriptorHeap[gPush.vertexIndex];
    ConstantBuffer<ObjectConstants> objectConstants = ResourceDescriptorHeap[gPush.objectIndex]; 

    Vertex vertex = vertexBuffer[vertexID];

    VertexOut vout;
    float4 posWorld = mul(float4(vertex.pos, 1.0f), objectConstants.world);
    vout.posH = mul(posWorld, gFrameConstants.viewProj);
    vout.posWorld = posWorld.xyz;
    vout.normal = mul(vin.normal, (float3x3) gObjectConstants.world);
    vout.uv = mul(mul(float4(vin.uv, 0.0f, 1.0f), gObjectConstants.texTransform), gMaterial.texTransform).xy;
    return vout;
}

float4 PS(VertexOut vout) : SV_TARGET
{
    Texture2D<float4> albedoTex = ResourceDescriptorHeap[gMaterial.albedoIndex];
    float4 diffuseAlbedo = albedoTex.Sample(gSamplerPointWrap, vout.uv);
    clip(diffuseAlbedo.a - 0.1f);
    float3 normal = normalize(vout.normal);
    float3 toEye = gFrameConstants.viewPos.xyz - vout.posWorld;
    float distToEye = length(toEye);
    toEye /= distToEye;
    float4 ambient = gFrameConstants.ambientLight * diffuseAlbedo;
    float3 color = ambient.xyz;
    for (int i = 0; i < gFrameConstants.numLights; i++)
    {
        Light light = gFrameConstants.lights[i];
        switch (gFrameConstants.lights[i].type) 
        {
        case LIGHT_TYPE_DIRECTIONAL:
            color += ComputeDirectionalLight(light, gMaterial, normal, toEye, diffuseAlbedo.xyz);
            break;
        case LIGHT_TYPE_POINT:
            color += ComputePointLight(light, gMaterial, vout.posWorld, normal, toEye, diffuseAlbedo.xyz);
            break;
        default:
            break;
        }
    }

    float fogFactor = saturate((distToEye - gFrameConstants.fogStart) / gFrameConstants.fogRange);
    color = lerp(color, gFrameConstants.fogColor, fogFactor);
    return float4(color, diffuseAlbedo.a); 
    //  return float4(0.0f, vout.uv.y, 0.0f, 1.0f);
}
