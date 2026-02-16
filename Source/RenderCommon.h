#pragma once

#include "Common.h"
#include "Math.h"
#include "DynArray.h"

using BufferHandle = void*;

struct MeshGeometry
{
    usize vertexOffset;
    usize vertexCount;
    usize indexOffset;
    usize indexCount;
};

struct Renderable
{
    MeshGeometry geometry;
    Math::Mat4 transform;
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
