#include "ShaderStore.h"
#include "Core/File.h"
#include "Core/Logger.h"

namespace Graphics
{
void ShaderStore::Init()
{
    mArena.Init(1_MB, 0);
    auto loadShader = [&](StringView name) -> Shader {
        auto path = String{"Shaders/"}.AppendPath(name).AppendExtension("cso");
        const FileData fileData = gFileSystem.ReadBinaryEntire(path, mArena);
        return {.code = fileData.mem, .codeSize = fileData.size};
    };

    for (const auto& entry : gFileSystem.IterateDir("Shaders"))
    {
        if (entry.GetPath().GetExtension() != "cso")
            continue;

        const String name = String{entry.GetPath()}.StripFileExtension();
        mShaders.Insert(ToStringID(name), loadShader(name)); //
    }
}

void ShaderStore::Shutdown()
{
    mArena.Free();
}

Shader ShaderStore::GetShader(StringID name)
{
    if (auto it = mShaders.Find(name); it != mShaders.end())
        return it->second;
    LOG_ERROR("Failed to load shader {}", name);
    return {};
}
} // namespace Graphics
