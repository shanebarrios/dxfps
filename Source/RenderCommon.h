#pragma once

#include "Common.h"
#include "DynArray.h"
#include "Graphics.h"
#include "Math.h"
#include "ShaderShared.h"

using MaterialHandle = usize;

struct Mesh
{
    Graphics::GPUBuffer* vertexBuffer;
    Graphics::GPUBuffer* indexBuffer;
    u32 indexCount;
};

struct Renderable
{
    Math::Mat4 transform;
    Mesh* mesh;
    MaterialHandle material;
};

struct CPUGeometry
{
    DynArray<Vertex> vertices;
    DynArray<u16> indices;
};
