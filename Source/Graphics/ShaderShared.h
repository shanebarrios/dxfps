#ifdef __cplusplus
#pragma once
#include "Core/Common.h"
#include "Lib/Math.h"

#define uint u32
#define float2 Math::Float2
#define float3 Math::Float3
#define float4 Math::Float4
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

struct MaterialConstants
{
    float3 specular;
    float3 diffuse;
    float3 ambient;
    float shininess;
    float dissolve;

    uint specularIndex;
    uint diffuseIndex;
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

#ifdef __cplusplus
#undef uint
#undef float2
#undef float3
#undef float4
#undef float4x4
#endif
