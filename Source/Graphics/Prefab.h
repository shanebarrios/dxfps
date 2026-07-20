#pragma once

#include "Graphics/Mesh.h"
#include "Lib/Math.h"

struct PrefabNode
{
    Math::Mat4 localTransform;
    i32 parent;
    AssetHandle<Gfx::Mesh> mesh;
};

struct Prefab
{
    DynArray<PrefabNode> nodes;
};
