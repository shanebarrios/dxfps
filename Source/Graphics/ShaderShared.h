#ifdef __cplusplus
#pragma once
#include "Lib/Math.h"
#include "Lib/Types.h"

#define uint u32
#define uint4 Uint4
#define float2 Float2
#define float3 Float3
#define float4 Float4
#define float4x4 Matrix4<float>

enum class LightType
{
    Point,
    Spot
};

#else

enum LightType
{
    LightType_Point,
    LightType_Spot
};

#endif

#define MAX_LIGHTS 16
#define INVALID_TEX_INDEX 0xFFFFFFFF

struct InstanceData
{
    uint objectIndex;
};

struct ObjectData
{
    float4x4 transform;
    uint4 vertexBufferIndices;
};

struct DrawArgs
{
    uint firstInstanceIndex;
    uint materialIndex;
    uint instanceBufferIndex;
};

struct IndirectDrawArgs
{
    uint firstInstanceIndex;
    uint materialIndex;
    uint instanceBufferIndex;
    uint indexCountPerInstance;
    uint instanceCount;
    uint startIndexLocation;
    int baseVertexLocation;
    uint startInstanceLocation;
};

// TODO: This should be frame buffered and marked with the number of frames dirty,
// in case material is updated after initialization.
struct ShaderMaterial
{
    float4 baseColorFactors;
    float4 occRoughMetalNormalFactors;
    float2 uvScale;
    float2 uvTranslate;
    uint baseColorTex;
    uint occRoughMetalTex;
    uint normalTex;
    float alphaCompare;
    float f0;
    float sssStrength;
};

struct ShaderLight
{
    LightType type;
    float3 color;
    float cosInner; // Used for spot light only
    float3 direction;
    float3 position;
    float cosOuter; // Used for spot light only
    uint depthTex;
    uint pad0;
    uint pad1;
    uint pad2;
    float4x4 matrix;
};

struct CameraConstants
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
};

struct FrameConstants
{
    float4 ambientLight;
    float totalTime;
    uint numLights;
    uint materialBufferIndex;
    float deltaTime;
    ShaderLight lights[MAX_LIGHTS];
    uint objectBufferIndex;
    uint shIndex;
};

#ifdef __cplusplus
#undef uint
#undef float2
#undef float3
#undef float4
#undef float4x4
#endif
