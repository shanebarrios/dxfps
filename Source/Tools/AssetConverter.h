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
    Emissive,
    HDR
};

struct GLTFConvertArgs
{
    StringView inFile;
    StringView relativeOutFolder;
};

bool ConvertGLTF(const GLTFConvertArgs& args);

bool ConvertTex(StringView inFile, StringView outFile, TexType type);

bool IsCubemapFaceTexture(StringView name);

bool ConvertCubemap(StringView inFolder, StringView outFile);
} // namespace Assets
