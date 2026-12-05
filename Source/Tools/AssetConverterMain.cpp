#include "AssetConverter.h"
#include "Assets/AssetLib.h"
#include "Core/File.h"
#include "Core/Logger.h"
#include "Core/Memory.h"
#include "Lib/String.h"
#include "Lib/Timer.h"

static void Init()
{
    Platform::Init();
    gMemorySystem.Init();
    gFileSystem.Init();
    gLogger.Init();
}

// --rebuild <all/textures/prefabs/prefab <name>>

int main(int argc, char** argv)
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
            LOG_INFO("Found gltf file at {}", entry.GetPath());
            gFileSystem.CreateDir(Assets::GetPath(outPath));
            Assets::GLTFConvertArgs args{inFilePath, outPath};
            Assets::ConvertGLTF(args);
        }
    }

    timer.Tick();
    LOG_INFO("Finished in {} seconds", timer.GetDeltaTime());
    return 0;
}
