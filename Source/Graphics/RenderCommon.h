#pragma once

#include "Graphics/Graphics.h"
#include "Graphics/ShaderShared.h"
#include "Lib/DynArray.h"
#include "Lib/Types.h"

using MaterialIndex = usize;

enum class PassType
{
    Opaque,
    Transparent,
    Terrain
};

struct Material
{
    Float3 ambient;
    Float3 specular;
    Float3 diffuse;
    float shininess;
    float dissolve;

    Float2 uvScale;
    Float2 uvTranslate;

    Graphics::Texture* ambientMap;
    Graphics::Texture* specularMap;
    Graphics::Texture* diffuseMap;
    Graphics::Texture* shininessMap;

    PassType passType;
    bool dirty;

    constexpr Material& InitDefault()
    {
        ambient = {1.0f, 1.0f, 1.0f};
        specular = {1.0f, 1.0f, 1.0f};
        diffuse = {1.0f, 1.0f, 1.0f};
        shininess = 32;
        dissolve = 1.0f;
        uvScale = {1.0f, 1.0f};
        uvTranslate = {0.0f, 0.0f};
        ambientMap = nullptr;
        specularMap = nullptr;
        diffuseMap = nullptr;
        shininessMap = nullptr;
        passType = PassType::Opaque;
        dirty = true;
        return *this;
    }
};

struct Submesh
{
    u32 indexBegin;
    u32 indexCount;
    MaterialIndex material;
};

struct MeshBuffers
{
    Graphics::GPUBuffer* vertex;
    Graphics::GPUBuffer* index;
};

struct Mesh
{
    MeshBuffers buffers;
    DynArray<Submesh> submeshes;
};

struct Renderable
{
    Graphics::GPUBuffer* vertexBuffer;
    Graphics::GPUBuffer* indexBuffer;
    MaterialIndex material;
    Math::Mat4 transform;
    u32 indexBegin;
    u32 indexCount;
};

struct DrawQueue
{
    DynArray<Renderable> opaqueObjects;
    DynArray<Renderable> transparentObjects;
    DynArray<Renderable> terrainObjects;

    void Clear()
    {
        opaqueObjects.Clear();
        transparentObjects.Clear();
        terrainObjects.Clear();
    }
};

struct CPUGeometry
{
    DynArray<Vertex> vertices;
    DynArray<u16> indices;
};

struct CPUPatchGeometry
{
    DynArray<Float3> vertices;
    DynArray<u16> indices;
};
