#pragma once

#include "Graphics/RenderCommon.h"
#include "Lib/DynArray.h"
#include "Lib/HashTable.h"
#include "Lib/String.h"
#include "Lib/Utility.h"

namespace Obj
{
using MaterialID = u32;

struct Material
{
    StringID name;
    Math::Float3 ambient;
    Math::Float3 diffuse;
    Math::Float3 specular;
    float shininess;
    float dissolve;
    StringID ambientMap;
    StringID diffuseMap;
    StringID specularMap;
    StringID shininessMap;
};

struct Submesh
{
    u32 indexBegin;
    u32 indexCount;
    MaterialID materialIndex;
};

struct Model
{
    DynArray<Vertex> vertices;
    DynArray<u16> indices;
    DynArray<Material> materials;
    DynArray<Submesh> submeshes;
};

Optional<Model> Load(StringView path);

StringView GetErrReason();

} // namespace Obj
