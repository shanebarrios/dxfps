#pragma once

#include "Graphics/Graphics.h"
#include "Graphics/Material.h"
#include "Graphics/ShaderShared.h"
#include "Lib/DynArray.h"
#include "Lib/Types.h"

using MaterialIndex = i32;
using MeshIndex = u32;

enum class BlendMode
{
    Opaque,
    Transparent
};

struct Material
{
    enum Flags : u32
    {
        None = 0,
        Dirty = 1 << 0,
        DoubleSided = 1 << 1,
    };

    Float4 baseColorFactors = {1.0f, 1.0f, 1.0f, 1.0f};
    Float4 metalRoughFactors = {1.0f, 1.0f, 1.0f, 1.0f};

    Graphics::Texture* baseColorTex = nullptr;
    Graphics::Texture* metalRoughTex = nullptr;

    Float2 uvScale = {1.0f, 1.0f};
    Float2 uvTranslate = {0.0f, 0.0f};

    BlendMode blendMode = BlendMode::Opaque;
    u32 flags = Flags::Dirty;

    constexpr bool IsDirty() const { return flags & Flags::Dirty; }
    constexpr void ClearDirty() { flags &= ~Flags::Dirty; }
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
    DynArray<Vertex> vertices;
    DynArray<u32> indices;
    DynArray<Submesh> submeshes;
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
