#pragma once

#include "Common.h"
#include "DynArray.h"
#include "Graphics.h"
#include "ShaderShared.h"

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
