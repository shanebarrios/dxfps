#include "AssetLoader.h"
#include "Assets/AssetLib.h"
#include "Core/AssetManager.h"
#include "Core/File.h"
#include "Graphics/Prefab.h"

template <> bool AssetLoader<Prefab>::Load(StringView path, Prefab& asset)
{
    File* file = gFileSystem.OpenFileRead(Assets::GetPath(path));

    ArenaScope arena = gMemorySystem.GetScratch();

    Assets::PrefabHeader header;
    file->Read(&header, sizeof(header));
    ASSERT(header.magic == Assets::PrefabMagic &&
           header.version == Assets::PrefabVersion);
    const u32 n = header.nodeCount;

    auto* matrices = arena.AllocateArr<Matrix4<float>>(n);
    auto* parents = arena.AllocateArr<i32>(n);
    auto* strTableOffsets = arena.AllocateArr<i32>(n);
    auto* meshRefs = arena.AllocateArr<StringID>(n);

    file->Read(matrices, sizeof(matrices[0]) * n);
    file->Read(parents, sizeof(parents[0]) * n);
    file->Read(strTableOffsets, sizeof(strTableOffsets[0]) * n);
    file->Read(meshRefs, sizeof(meshRefs[0]) * n);
    gFileSystem.Close(file);

    asset.nodes.Reserve(n);

    for (u32 i = 0; i < n; i++)
    {
        PrefabNode node{};
        node.mesh = gAssetManager.LoadOrGet<Gfx::Mesh>(meshRefs[i]);
        node.localTransform = Math::Mat4{matrices[i].data};
        node.parent = parents[i];
        asset.nodes.Append(node);
    }

    return true;

    // DynArray<bool> finalized(n, false);

    // u32 resolved = 0;
    // while (resolved < n)
    // {
    //     for (u32 i = 0; i < n; i++)
    //     {
    //         if (finalized[i])
    //             continue;
    //         if (parents[i] == -1)
    //         {
    //             resolved++;
    //             finalized[i] = true;
    //         }
    //         else if (finalized[parents[i]])
    //         {
    //             const Math::Mat4 localTransform =
    //             Math::Mat4(matrices[i].data); const Math::Mat4
    //             parentTransform =
    //                 Math::Mat4(matrices[parents[i]].data);
    //             const Math::Mat4 worldTransform =
    //                 localTransform * parentTransform;
    //             Math::Mat4Cpy(worldTransform, matrices[i].data);
    //             resolved++;
    //             finalized[i] = true;
    //         }
    //     }
    // }
}

template <> void AssetLoader<Prefab>::Unload(Prefab& asset)
{
    for (PrefabNode& node : asset.nodes)
    {
        gAssetManager.Release(node.mesh);
    }
}
