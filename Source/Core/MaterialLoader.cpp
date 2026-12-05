#include "Assets/AssetLib.h"
#include "Core/AssetLoader.h"
#include "Core/AssetManager.h"
#include "Core/File.h"
#include "Graphics/RenderCommon.h"

template <> bool AssetLoader<Material>::Load(StringView path, Material& asset)
{
    File* file = gFileSystem.OpenFileRead(Assets::GetPath(path));
    if (!file)
        return false;

    Assets::MatHeader header;
    file->Read(&header, sizeof(header));

    const StringID baseColorName =
        header.textures[Assets::TextureSlot::BaseColor];
    const StringID occRoughMetalName =
        header.textures[Assets::TextureSlot::MetallicRoughness];
    const StringID normalName = header.textures[Assets::TextureSlot::Normal];

    asset.baseColorFactors = header.baseColorFactor;
    asset.baseColorTex =
        baseColorName ? gAssetManager.LoadOrGet<Gfx::Texture>(baseColorName)
                      : AssetHandle<Gfx::Texture>{};
    asset.occRoughMetalNormalFactors.x = header.occlusionStrength;
    asset.occRoughMetalNormalFactors.y = header.roughnessFactor;
    asset.occRoughMetalNormalFactors.z = header.metallicFactor;
    asset.occRoughMetalNormalFactors.w = header.normalScale;
    asset.occRoughMetalTex =
        occRoughMetalName
            ? gAssetManager.LoadOrGet<Gfx::Texture>(occRoughMetalName)
            : AssetHandle<Gfx::Texture>{};
    asset.normalTex = normalName
                          ? gAssetManager.LoadOrGet<Gfx::Texture>(normalName)
                          : AssetHandle<Gfx::Texture>{};
    asset.blendMode = header.blendMode;
    asset.alphaCompare = header.alphaCutoff;
    asset.flags = header.flags | Material::Dirty;
    if (asset.blendMode == BlendMode::Opaque)
        asset.flags |= Material::CastsShadow;

    char name[256];
    file->Read(name, header.nameLen);
    asset.name = String{name, header.nameLen};
    gFileSystem.Close(file);
    return true;
}

template <> void AssetLoader<Material>::Unload(Material& asset)
{
    gAssetManager.Release(asset.baseColorTex);
    gAssetManager.Release(asset.normalTex);
    gAssetManager.Release(asset.occRoughMetalTex);
}
