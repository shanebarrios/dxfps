#pragma once

#include "Graphics/RenderCommon.h"
#include "Lib/DynArray.h"
#include "Tools/GLTFLoader.h"

DynArray<Mesh> LoadAndConvertMeshes(StringView path);
