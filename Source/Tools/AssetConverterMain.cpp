#include "AssetConverter.h"
#include "Assets/AssetLib.h"
#include "Core/File.h"
#include "Core/Memory.h"
#include "Lib/Timer.h"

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

    Timer timer{};

    for (const auto& entry : gFileSystem.IterateDirRecursive(baseInDir))
    {
        if (!entry.IsRegularFile())
            continue;

        const StringView inFilePath = entry.GetPath();
        const StringView outPath = entry.GetPath().GetParentPath();

        if (entry.GetPath().GetExtension() == "gltf")
        {
            Platform::Printf("Found gltf file at %s\n", entry.GetPath().CStr());
            gFileSystem.CreateDir(Assets::GetPath(outPath));
            Assets::GLTFConvertArgs args{inFilePath, outPath};
            Assets::ConvertGLTF(args);
        }
    }

    timer.Tick();
    Platform::Printf("Finished in %f seconds\n", timer.GetDeltaTime());
    return 0;
}
