#include "Core/AssetManager.h"
#include "Assets/AssetLib.h"
#include "Core/File.h"
#include "Core/Logger.h"

void AssetManager::Init()
{
    mTextures.Init(1000);
    mMeshes.Init(1000);
    mMaterials.Init(1000);
    mPrefabs.Init(1000);

    for (const auto& entry :
         gFileSystem.IterateDirRecursive(Assets::ExportPath))
    {
        const String& name = entry.GetPath();
        const StringID id = ToStringID(name);
        auto [it, inserted] = mInternedPaths.Insert(id, name);
        if (!inserted || id == 0)
            LOG_ERROR("String ID collision with {} -> {}!", name, id);
    }
}

void AssetManager::Shutdown()
{
    mTextures.Shutdown();
    mMeshes.Shutdown();
    mMaterials.Shutdown();
}

Optional<String> AssetManager::ResolveHashedPath(StringID hashed)
{
    auto it = mInternedPaths.Find(hashed);
    return it == mInternedPaths.end() ? NullOpt : Optional{it->second};
}

void AssetManager::SetMaterialIOR(StringID id, float ior)
{
    auto mat = mMaterials.Get(id);
    if (!mat)
        return;
    mat->ior = ior;
    mat->flags |= Material::Dirty;
    mMaterials.Release(mat);
}