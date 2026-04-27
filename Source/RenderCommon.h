#pragma once

#include "Common.h"
#include "DynArray.h"
#include "Graphics.h"
#include "Math.h"
#include "ShaderShared.h"

using MaterialIndex = usize;

struct RenderMaterial
{
    Math::Float3 specular;
    Math::Float3 diffuse;
    Math::Float3 ambient;
    float shininess;
    MaterialIndex index;
};

struct Submesh
{
    u32 indexBegin;
    u32 indexCount;
    RenderMaterial* material;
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
