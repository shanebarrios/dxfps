#pragma once

#include "Lib/String.h"
#include "Lib/Types.h"

namespace Assets
{

enum class Mode
{
    All,
    Textures,
    Prefabs,
    SingleTarget
};

enum class TexType
{
    Unknown,
    BaseColor,
    MetalRoughOcclusion,
    Normal,
    Emissive
};

struct GLTFConvertArgs
{
    StringView inFile;
    StringView relativeOutFolder;
};

bool ConvertGLTF(const GLTFConvertArgs& args);

bool ConvertTex(StringView inFile, StringView outFile, TexType type);
} // namespace Assets
