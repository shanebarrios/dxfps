#pragma once

#include "Common.h"
#include "DynArray.h"
#include "Math.h"

using BufferHandle = void*;
using MaterialHandle = usize;
using DescriptorIndex = u32;

struct MeshGeometry
{
    usize vertexOffset;
    usize vertexCount;
    usize indexOffset;
    usize indexCount;
};

struct Renderable
{
    Math::Mat4 transform;
    Math::Mat4 texTransform;
    MeshGeometry geometry;
    MaterialHandle material;
};

struct Vertex
{
    Math::Float3 pos;
    Math::Float3 normal;
    Math::Float2 uv;
};

struct CPUGeometry
{
    DynArray<Vertex> vertices;
    DynArray<u16> indices;
};

struct Material
{
    Math::Mat4 texTransform;
    Math::Float4 color;
    Math::Float3 fresnelR0;
    DescriptorIndex albedoIndex;
    float roughness;
};
