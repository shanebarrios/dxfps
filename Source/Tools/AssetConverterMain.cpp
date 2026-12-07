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

// TODO: Make this so that there are more command line arguments, such as
// force rebuild, only rebuild certain file(s), etc. 
// In force rebuild, it should rebuild every asset.
// Otherwise, it should not rebuild if a converted asset already exists. 

// TODO: There should be some metadata associated with different assets so
// we convert them in the proper manner, instead of just guessing the best way.
// E.g. right now we generate mipmaps for all textures, but maybe we don't always want that.

// TODO: This is easily parallelizable (not sure if I spelled that right)

// TODO: The paths are sometimes confusing, as sometimes a function will prefix an argument
// with ../Assets or ../AssetsExport, and sometimes not. 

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

        const auto extension = entry.GetPath().GetExtension();
        const Array<StringView, 2> extensions{"gltf", "hdr"};

        if (auto it = Find(extensions.begin(), extensions.end(), extension);
            it != extensions.end())
        {
            LOG_INFO("Found {} file at {}", *it, entry.GetPath());
            gFileSystem.CreateDir(Assets::GetPath(outPath));

            if (extension == "gltf")
            {
                continue;
                Assets::GLTFConvertArgs args{inFilePath, outPath};
                Assets::ConvertGLTF(args);
            }
            else if (extension == "hdr")
            {
                const String stem = String{inFilePath}.GetFilenameNoExtension();
                if (Assets::IsCubemapFaceTexture(StringView{stem}))
                {
                    if (stem == "px")
                    {
                        const String outFile =
                            Assets::GetPath(String{outPath}
                                                .AppendPath("cubemap")
                                                .AppendExtension("dds"));
                        Assets::ConvertCubemap(outPath, outFile);
                    }
                    continue;
                }

                const String inFile = Assets::GetRawPath(inFilePath);
                const String outFile = Assets::GetPath(inFilePath)
                                           .StripFileExtension()
                                           .AppendExtension("dds");
                Assets::ConvertTex(inFile, outFile, Assets::TexType::HDR);
            }
        }
    }

    timer.Tick();
    LOG_INFO("Finished in {} seconds", timer.GetDeltaTime());
    return 0;
}
