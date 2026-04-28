#pragma once

#include "DynArray.h"
#include "HashTable.h"
#include "RenderCommon.h"
#include "String.h"
#include "Utility.h"

namespace Obj
{
using MaterialID = u32;

struct Model
{
    DynArray<Vertex> vertices;
    DynArray<u16> indices;
    DynArray<MaterialConstants> materials;
    DynArray<Submesh> submeshes;
};

Optional<Model> Load(StringView path);

StringView GetErrReason();

} // namespace Obj
