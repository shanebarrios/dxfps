#pragma once

#include "Graphics/Graphics.h"
#include "Graphics/Renderer.h"
#include "Lib/Collision.h"

namespace Graphics
{

struct VertexPos32
{
    static constexpr DXGI_FORMAT Format = DXGI_FORMAT_R32G32B32_FLOAT;

    float x;
    float y;
    float z;
};

struct VertexNorm32
{
    static constexpr DXGI_FORMAT Format = DXGI_FORMAT_R32G32B32_FLOAT;

    float x;
    float y;
    float z;
};

struct VertexTan32
{
    static constexpr DXGI_FORMAT Format = DXGI_FORMAT_R32G32B32A32_FLOAT;

    float x;
    float y;
    float z;
    float w;
};

struct VertexUV32
{
    static constexpr DXGI_FORMAT Format = DXGI_FORMAT_R32G32_FLOAT;

    float u;
    float v;
};

struct BufferView
{
    Descriptor descriptor;
    usize offset;
    usize size;
};

struct Submesh
{
    u32 indexBegin;
    u32 indexCount;
    AssetHandle<Material> material;
    Math::AABB aabb;
};

struct Mesh
{
    void Free();

    Uint4 GetDescriptorIndices() const
    {
        return {posView.descriptor.index, normalView.descriptor.index,
                tangentView.descriptor.index, uvView.descriptor.index};
    }

    BufferView posView{};
    BufferView normalView{};
    BufferView tangentView{};
    BufferView uvView{};
    BufferView indexView{};
    MeshSuballocation suballocation{};
    DynArray<Submesh> submeshes{};
};
} // namespace Graphics
