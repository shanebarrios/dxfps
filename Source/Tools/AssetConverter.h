#pragma once

#include "Lib/String.h"
#include "Lib/Types.h"

namespace Assets
{

enum class TexType
{
    Unknown,
    Normal
};

bool ConvertGLTF(StringView inFile, StringView cookedAssetsDir,
                 StringView relativeOutFolder);

bool ConvertTex(StringView inPath, StringView outPath, TexType type);
} // namespace Assets
