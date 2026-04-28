#pragma once

#include "Graphics/RenderCommon.h"
#include "Lib/DynArray.h"
#include "Lib/HashTable.h"
#include "Lib/String.h"
#include "Lib/Utility.h"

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
