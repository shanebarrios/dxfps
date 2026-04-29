#pragma once

#include "Core/Common.h"
#include "Graphics/Graphics.h"
#include "Graphics/ShaderShared.h"
#include "Lib/DynArray.h"

using MaterialIndex = usize;

enum class PassType
{
    Opaque,
    Transparent
};

struct Material
{
    Math::Float3 ambient;
    Math::Float3 specular;
    Math::Float3 diffuse;
    float shininess;
    float dissolve;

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
};

struct CPUGeometry
{
    DynArray<Vertex> vertices;
    DynArray<u16> indices;
};
