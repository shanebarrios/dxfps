#ifdef __cplusplus
#pragma once
#include "Lib/Math.h"
#include "Lib/Types.h"

#define uint u32
#define float2 Float2
#define float3 Float3
#define float4 Float4
#define float4x4 Math::Mat4

enum class LightType
{
    Directional,
    Point
};

#else

enum LightType
{
    LightType_Directional,
    LightType_Point
};

#endif

#define MAX_LIGHTS 16
#define INVALID_TEX_INDEX 0xFFFFFFFF

struct ObjectPushConstants
{
    float4x4 transform;
    uint vertexBufferIndex;
    uint materialIndex;
};

struct Light
{
    LightType type;
    float3 specular;
    float3 diffuse;
    float pad0;
    float3 direction;
    float pad1;
    float3 position;
    float pad2;
};

struct FrameConstants
{
    float4x4 view;
    float4x4 invView;
    float4x4 proj;
    float4x4 invProj;
    float4x4 viewProj;
    float4x4 invViewProj;

    float4 eyePos;
    float2 renderTargetSize;
    float2 invRenderTargetSize;
    float nearPlane;
    float farPlane;
    float totalTime;
    float deltaTime;

    float4 ambientLight;
    Light lights[MAX_LIGHTS];
    uint numLights;
    uint materialBufferIndex;
};

struct ShaderMaterial
{
    float3 specular;
    float3 diffuse;
    float3 ambient;
    float shininess;
    float dissolve;

    uint ambientMap;
    uint specularMap;
    uint diffuseMap;
    uint shininessMap;

    float2 uvScale;
    float2 uvTranslate;

    void Init()
    {
        specular = float3(1.0f, 1.0f, 1.0f);
        diffuse = float3(1.0f, 1.0f, 1.0f);
        ambient = float3(1.0f, 1.0f, 1.0f);
        shininess = 32;
        dissolve = 1.0f;
        ambientMap = INVALID_TEX_INDEX;
        specularMap = INVALID_TEX_INDEX;
        diffuseMap = INVALID_TEX_INDEX;
        shininessMap = INVALID_TEX_INDEX;
        uvScale = float2(1.0f, 1.0f);
        uvTranslate = float2(0.0f, 0.0f);
    }
};

struct Vertex
{
    float3 pos;
    float uvX;
    float3 normal;
    float uvY;

#ifdef __cplusplus
    bool operator==(const Vertex& other) const = default;
#endif
};

struct BillboardVertex
{
    float3 pos;
    uint texIndex;
    float2 size;
};

#ifdef __cplusplus
#undef uint
#undef float2
#undef float3
#undef float4
#undef float4x4
#endif
