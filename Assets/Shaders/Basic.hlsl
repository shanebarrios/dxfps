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
};

struct Material
{
    float4 diffuseAlbedo;
    float3 fresnelR0;
    float roughness;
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
};


struct VertexIn
{
    float3 pos : POSITION;
    float3 normal : NORMAL;
    float2 uv : UV;
};

struct VertexOut
{
    float4 posH : SV_POSITION;
    float3 posWorld : TEXCOORD0;
    float3 normal : TEXCOORD1;
    float2 uv : TEXCOORD2;
};

ConstantBuffer<ObjectConstants> gObjectConstants : register(b0);
ConstantBuffer<Material> gMaterial : register(b1);
ConstantBuffer<FrameConstants> gFrameConstants : register(b2);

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

float3 ToonDiffuse(float3 diffuse)
{
    float3 result;
    for (int i = 0; i < 3; i++)
    {
        if (diffuse[i] <= 0.0f)
            result[i] = 0.4f;
        else if (diffuse[i] <= 0.5)
            result[i] = 0.6f;
        else
            result[i] = 1.0f;
    }
    return result;
}

float3 ToonSpecular(float3 specular)
{
    float3 result;
    for (int i = 0; i < 3; i++)
    {
        if (specular[i] <= 0.1f)
            result[i] = 0.0f;
        else if (specular[i] <= 0.8f)
            result[i] = 0.5f;
        else
            result[i] = 0.8f;
    }
    return result;
}

float3 BlinnPhong(float3 lightStrength, float3 lightDir, float3 normal, float3 toEye, Material mat)
{
    const float m = (1.0f - mat.roughness) * 256.0f;
    float3 halfVec = normalize(toEye + lightDir);
    float cosH = saturate(dot(normal, halfVec));

    float roughnessFactor = (m + 8.0f) / 8.0f * pow(cosH, m);
    float3 fresnelFactor = SchlickFresnel(mat.fresnelR0, normal, lightDir);
    float3 specularAlbedo = roughnessFactor * fresnelFactor;
    specularAlbedo = specularAlbedo / (specularAlbedo + 1.0f);

    return (ToonDiffuse(mat.diffuseAlbedo.rgb) + ToonSpecular(specularAlbedo)) * lightStrength;
}

float3 ComputeDirectionalLight(Light light, Material material, float3 normal, float3 toEye)
{
    float3 lightDir = -light.direction;
    float cosTheta = saturate(dot(normal, lightDir));
    float3 lightStrength = cosTheta * light.strength;
    return BlinnPhong(lightStrength, lightDir, normal, toEye, material);
}

float3 ComputePointLight(Light light, Material material, float3 pos, float3 normal, float3 toEye)
{
    float3 lightVec = light.position - pos;
    float distance = length(lightVec);

    if (distance > light.falloffEnd)
        return 0.0f;

    float attenuation = CalculateAttenuation(distance, light.falloffStart, light.falloffEnd);
    float3 lightDir = normalize(lightVec);
    float cosTheta = saturate(dot(normal, lightDir));
    float3 lightStrength = cosTheta * attenuation * light.strength;
    return BlinnPhong(lightStrength, lightDir, normal, toEye, material);
}

VertexOut VS(VertexIn vin)
{
    VertexOut vout;
    float4 posWorld = mul(float4(vin.pos, 1.0f), gObjectConstants.world);
    vout.posH = mul(posWorld, gFrameConstants.viewProj);
    vout.posWorld = posWorld.xyz;
    vout.normal = mul(vin.normal, (float3x3) gObjectConstants.world);
    vout.uv = vin.uv;
    return vout;
}

float4 PS(VertexOut vout) : SV_TARGET
{
    float3 color = gFrameConstants.ambientLight.xyz * gMaterial.diffuseAlbedo.xyz;
    float3 normal = normalize(vout.normal);
    float3 toEye = gFrameConstants.viewPos.xyz - vout.posWorld;
    for (int i = 0; i < gFrameConstants.numLights; i++)
    {
        Light light = gFrameConstants.lights[i];
        switch (gFrameConstants.lights[i].type) 
        {
        case LIGHT_TYPE_DIRECTIONAL:
            color += ComputeDirectionalLight(light, gMaterial, normal, toEye);
            break;
        case LIGHT_TYPE_POINT:
            color += ComputePointLight(light, gMaterial, vout.posWorld, normal, toEye);
            break;
        default:
            break;
        }
    }
    return float4(color, 1.0f);
    //  return float4(0.0f, vout.uv.y, 0.0f, 1.0f);
}
