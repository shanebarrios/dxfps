#pragma once

#include "Core/AssetPool.h"
#include "Graphics/Graphics.h"
#include "Graphics/Mesh.h"
#include "Graphics/Prefab.h"
#include "Lib/HashTable.h"

class AssetManager
{
  public:
    void Init();

    void Shutdown();

    template <typename T> AssetPool<T>& GetPool() = delete;

    template <> AssetPool<Gfx::Texture>& GetPool() { return mTextures; }
    template <> AssetPool<Gfx::Mesh>& GetPool() { return mMeshes; }
    template <> AssetPool<Material>& GetPool() { return mMaterials; }
    template <> AssetPool<Prefab>& GetPool() { return mPrefabs;  }

    template <typename T> AssetHandle<T> LoadOrGet(StringID id)
    {
        return GetPool<T>().LoadOrGet(id);
    };

    template <typename T> void Release(AssetHandle<T>& handle)
    {
        GetPool<T>().Release(handle);
        handle = {};
    };

    template <typename T> T* Resolve(AssetHandle<T> handle)
    {
        return GetPool<T>().Resolve(handle);
    }

    template <typename T> AssetHandle<T> Create(StringID id)
    {
        return GetPool<T>().Create(id);
    }

    Optional<String> ResolveHashedPath(StringID hashed);

    void SetMaterialIOR(StringID id, float ior);

  private:
    AssetPool<Gfx::Texture> mTextures;
    AssetPool<Gfx::Mesh> mMeshes;
    AssetPool<Material> mMaterials;
    AssetPool<Prefab> mPrefabs;

    HashTable<StringID, String> mInternedPaths{};
};

inline AssetManager gAssetManager;
