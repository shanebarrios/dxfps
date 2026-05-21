#include "AssetConverter.h"
#include "Core/File.h"
#include "Core/Memory.h"
#include <iostream>

static void Init()
{
    Platform::Init();
    gMemorySystem.Init();
    gFileSystem.Init();
}

int main()
{
    Init();

    const String baseInDir = "../Assets";
    const String baseOutDir = "../AssetsExport";

    for (const auto& entry : gFileSystem.IterateDirRecursive(baseInDir))
    {
        if (!entry.IsRegularFile())
            continue;

        const String inFilePath = String{baseInDir}.AppendPath(entry.GetPath());
        const String relativeOutDir = entry.GetPath().GetParentPath();

        if (inFilePath.GetExtension() == "gltf")
        {
            gFileSystem.CreateDirectory(
                String{baseOutDir}.AppendPath(relativeOutDir));
            Assets::ConvertGLTF(inFilePath, baseOutDir, relativeOutDir);
        }
    }
}
