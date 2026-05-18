#pragma once

#include "Lib/DynArray.h"
#include "Lib/String.h"
#include "Lib/Utility.h"

namespace Gltf
{
struct Node
{
    u32 meshIndex;
};

struct Scene
{
    DynArray<u32> nodeIndices{};
};

struct Attribute
{
};

struct Primitive
{
    i32 position = -1;
    i32 indices = -1;
};

struct Mesh
{
    DynArray<Primitive> primitives;
};

struct Buffer
{
    String uri;
    u32 byteLength;
};

struct BufferView
{
};

struct Accessor
{
};

struct Asset
{
    DynArray<Scene> scenes;
    DynArray<Node> nodes;
    DynArray<Mesh> meshes;
    DynArray<Buffer> buffers;
    DynArray<BufferView> bufferViews;
    DynArray<Accessor> accessor;
    u32 defaultSceneIndex;
};

Optional<Asset> Load(StringView path);
} // namespace Gltf
