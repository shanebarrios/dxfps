#pragma once

#include "Core/Common.h"
#include "Graphics/Graphics.h"
#include "Graphics/ShaderShared.h"
#include "Lib/DynArray.h"

using MaterialIndex = usize;

struct Submesh
{
    u32 indexBegin;
    u32 indexCount;
    MaterialIndex materialIndex;
};

struct Mesh
{
    Graphics::GPUBuffer* vertexBuffer;
    Graphics::GPUBuffer* indexBuffer;
    DynArray<Submesh> submeshes;
};

struct Renderable
{
    Math::Mat4 transform;
    Mesh* mesh;
};

struct CPUGeometry
{
    DynArray<Vertex> vertices;
    DynArray<u16> indices;
};
