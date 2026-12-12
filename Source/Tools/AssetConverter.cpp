#include "Tools/AssetConverter.h"
#include "Assets/AssetLib.h"
#include "Core/File.h"
#include "Core/Logger.h"
#include "Graphics/Mesh.h"
#include "Lib/Array.h"
#include "Lib/Assert.h"
#include "Lib/Collision.h"
#include "Lib/DynArray.h"
#include "Lib/HashTable.h"
#include "Lib/Timer.h"
#include "Platform/Win32/Win32Common.h"
#include "Tools/GLTFLoader.h"
#include <DirectXTex.h>

namespace Assets
{
using GLTF::Asset;

template <typename T> static u32 DataSize(const DynArray<T>& arr)
{
    return static_cast<u32>(arr.Size() * sizeof(T));
}

static String GetNameForGLTFMesh(const GLTF::Asset& asset, u32 meshIndex)
{
    const GLTF::Mesh& mesh = asset.meshes[meshIndex];

    return mesh.name.Empty() ? "Mesh_" + ToString(meshIndex)
                             : mesh.name + "_" + ToString(meshIndex);
}

static String GetNameForGLTFMaterial(const GLTF::Asset& asset, u32 matIndex)
{
    const GLTF::Material& mat = asset.materials[matIndex];
    return mat.name.Empty() ? "Mat_" + ToString(matIndex)
                            : mat.name + "_" + ToString(matIndex);
}

static void GenerateTangents(Span<const Graphics::VertexPos32> positions,
                             Span<const Graphics::VertexNorm32> normals,
                             Span<const Graphics::VertexUV32> uvs,
                             Span<const u32> indices,
                             Span<Graphics::VertexTan32> outTangents,
                             u32 vertexOffset, u32 indexOffset)
{
    ASSERT(indices.Size() % 3 == 0);

    DynArray<Math::Dir3> bittangents(outTangents.Size(), Math::Dir3{});
    DynArray<Math::Dir3> tangents(outTangents.Size(), Math::Dir3{});

    for (u32 i = indexOffset; i < indices.Size(); i += 3)
    {
        const u32 i0 = indices[i];
        const u32 i1 = indices[i + 1];
        const u32 i2 = indices[i + 2];

        const Math::Point3 p0{positions[i0].x, positions[i0].y,
                              positions[i0].z};
        const Math::Point3 p1{positions[i1].x, positions[i1].y,
                              positions[i1].z};
        const Math::Point3 p2{positions[i2].x, positions[i2].y,
                              positions[i2].z};

        const auto& uv0 = uvs[i0];
        const auto& uv1 = uvs[i1];
        const auto& uv2 = uvs[i2];

        const float du1 = uv1.u - uv0.u;
        const float du2 = uv2.u - uv0.u;
        const float dv1 = uv1.v - uv0.v;
        const float dv2 = uv2.v - uv0.v;

        const Math::Dir3 e1 = p1 - p0;
        const Math::Dir3 e2 = p2 - p0;

        const float det = du1 * dv2 - du2 * dv1;
        if (Math::Abs(det) < 1e-8f)
            continue;
        const float x = 1.0f / det;

        const Math::Dir3 T = x * (dv2 * e1 - dv1 * e2);
        const Math::Dir3 B = x * (-du2 * e1 + du1 * e2);

        tangents[i0] += T;
        tangents[i1] += T;
        tangents[i2] += T;
        bittangents[i0] += B;
        bittangents[i1] += B;
        bittangents[i2] += B;
    }

    for (u32 i = vertexOffset; i < tangents.Size(); i++)
    {
        const Math::Dir3 u1{normals[i].x, normals[i].y, normals[i].z};
        const Math::Dir3 u2 = tangents[i] - Math::Project(tangents[i], u1);
        const Math::Dir3 u3 = bittangents[i] -
                              Math::Project(bittangents[i], u1) -
                              Math::Project(bittangents[i], u2);
        // Normal is already normalized
        const Math::Dir3 N = u1;
        const Math::Dir3 T = Math::Normalized(u2);
        const Math::Dir3 B = Math::Normalized(u3);
        const float w =
            Math::DotScalar(Math::Cross(N, T), B) < 0.0f ? 1.0f : -1.0f;

        const Float3 storage = T;
        outTangents[i] = {storage.x, storage.y, storage.z, w};
    }
}

static void ConvertGLTFMeshes(const GLTF::Asset& asset,
                              const GLTFConvertArgs& args)
{
    DynArray<u32> indices{};

    DynArray<Graphics::VertexPos32> positions{};
    DynArray<Graphics::VertexNorm32> normals{};
    DynArray<Graphics::VertexTan32> tangents{};
    DynArray<Graphics::VertexUV32> uvs{};

    u32 meshIndex = 0;
    for (const GLTF::Mesh& gltfMesh : asset.meshes)
    {
        const String meshName = GetNameForGLTFMesh(asset, meshIndex);
        DynArray<SubmeshRecord> submeshes{};
        submeshes.Reserve(gltfMesh.primitives.Size());

        for (const GLTF::Primitive& primitive : gltfMesh.primitives)
        {
            if (primitive.indices < 0 || primitive.position < 0)
                continue;

            const u32 vertexBegin = static_cast<u32>(positions.Size());

            SubmeshRecord submesh{};
            submesh.indexBegin = static_cast<u32>(indices.Size());
            submesh.indexCount = asset.accessors[primitive.indices].count;

            if (primitive.material != -1)
            {
                const String matPath = String{args.relativeOutFolder}
                                           .AppendPath(GetNameForGLTFMaterial(
                                               asset, primitive.material))
                                           .AppendExtension("matl");
                submesh.materialPath = ToStringID(matPath);
            }

            const GLTF::Accessor& indexAccessor =
                asset.accessors[primitive.indices];
            indices.Reserve(indices.Size() + indexAccessor.count);
            GLTF::IterateAccessor<u32>(asset, indexAccessor, [&](u32 index) {
                indices.Append(index + vertexBegin);
            });

            const GLTF::Accessor& posAccessor =
                asset.accessors[primitive.position];

            positions.Resize(positions.Size() + posAccessor.count);
            normals.Resize(normals.Size() + posAccessor.count);
            tangents.Resize(tangents.Size() + posAccessor.count);
            uvs.Resize(uvs.Size() + posAccessor.count);

            Math::AABB aabb{};

            GLTF::IterateAccessorWithIndex<Float3>(
                asset, posAccessor, [&](Float3 pos, usize i) {
                    positions[vertexBegin + i] = {-pos.x, pos.y, pos.z};
                    aabb.Expand(Math::Point3{-pos.x, pos.y, pos.z});
                });

            ASSERT(!aabb.IsDegenerate());

            submesh.boundMin = aabb.min;
            submesh.boundMax = aabb.max;

            if (primitive.normal != -1)
            {
                const GLTF::Accessor& normalAccessor =
                    asset.accessors[primitive.normal];
                ASSERT(normalAccessor.count == posAccessor.count);

                GLTF::IterateAccessorWithIndex<Float3>(
                    asset, normalAccessor, [&](Float3 n, usize i) {
                        normals[vertexBegin + i] = {-n.x, n.y, n.z};
                    });
            }
            else
            {
                LOG_ERROR(
                    "GLTF is missing normals (fix my code to handle this)");
                ASSERT(false);
                return;
            }

            if (primitive.uv0 != -1)
            {
                const GLTF::Accessor& uvAccessor =
                    asset.accessors[primitive.uv0];
                ASSERT(uvAccessor.count == posAccessor.count);
                GLTF::IterateAccessorWithIndex<Float2>(
                    asset, uvAccessor, [&](Float2 uv, usize i) {
                        uvs[vertexBegin + i] = {uv.x, uv.y};
                    });
            }
            else
            {
                LOG_ERROR("GLTF is missing uvs (fix my code to handle this)");
                ASSERT(false);
                return;
            }

            if (primitive.tangent != -1)
            {
                const GLTF::Accessor& tangentAccessor =
                    asset.accessors[primitive.tangent];
                ASSERT(tangentAccessor.count == posAccessor.count);
                GLTF::IterateAccessorWithIndex<Float4>(
                    asset, tangentAccessor, [&](Float4 tangent, usize i) {
                        tangents[vertexBegin + i] = {-tangent.x, tangent.y,
                                                     tangent.z, -tangent.w};
                    });
            }
            else
            {
                GenerateTangents(positions, normals, uvs, indices, tangents,
                                 vertexBegin, submesh.indexBegin);
            }

            submeshes.Append(submesh);
        }

        for (u32 i = 0; i < indices.Size(); i += 3)
        {
            // GLTF uses a different winding order than the engine
            Swap(indices[i + 1], indices[i + 2]);
        }

        MeshHeader header{};
        header.magic = MeshMagic;
        header.version = MeshVersion;
        header.vertexCount = static_cast<u32>(positions.Size());
        header.indexCount = static_cast<u32>(indices.Size());
        header.submeshCount = static_cast<u32>(submeshes.Size());
        header.positionFormat = Graphics::VertexPos32::Format;
        header.normalFormat = Graphics::VertexNorm32::Format;
        header.tangentFormat = Graphics::VertexTan32::Format;
        header.uvFormat = Graphics::VertexUV32::Format;
        header.indexFormat = DXGI_FORMAT_R32_UINT;

        const String outFile = Assets::GetPath(
            String{args.relativeOutFolder}.AppendPath(meshName).AppendExtension(
                "mesh"));

        File* file = gFileSystem.OpenFileWrite(outFile);
        file->Write(&header, sizeof(header));
        file->Write(submeshes.Data(), DataSize(submeshes));
        file->Write(positions.Data(), DataSize(positions));
        file->Write(normals.Data(), DataSize(normals));
        file->Write(tangents.Data(), DataSize(tangents));
        file->Write(uvs.Data(), DataSize(uvs));
        file->Write(indices.Data(), DataSize(indices));
        gFileSystem.Close(file);

        LOG_INFO("Created mesh {} at {}", meshName, outFile);

        positions.Clear();
        normals.Clear();
        tangents.Clear();
        uvs.Clear();
        indices.Clear();
        meshIndex++;
    }
}

static void ConvertGLTFNodes(const GLTF::Asset& asset,
                             const GLTFConvertArgs& args, StringView prefabName)
{
    const u32 n = static_cast<u32>(asset.nodes.Size());

    DynArray<Array<float, 16>> transforms(n);
    DynArray<i32> parents(n, -1);
    DynArray<i32> stringTableOffsets(n, -1);
    DynArray<StringID> meshRefs(n, StringID{});
    DynArray<char> stringTable{};

    u32 nodeIndex = 0;
    for (const GLTF::Node& node : asset.nodes)
    {
        const Math::Mat4 correctedTransform =
            Math::Mat4::Scale(-1.0f, 1.0f, 1.0f) * node.transform *
            Math::Mat4::Scale(-1.0f, 1.0f, 1.0f);
        Math::Mat4Cpy(correctedTransform, transforms[nodeIndex].Data());
        if (!node.name.Empty())
        {
            const u32 base = static_cast<u32>(stringTable.Size());
            stringTableOffsets[nodeIndex] = static_cast<i32>(base);
            stringTable.Resize(base + node.name.Size() + 1);
            for (u32 i = 0; i < node.name.Size(); i++)
            {
                stringTable[base + i] = node.name[i];
            }
            stringTable[base + node.name.Size()] = '\0';
        }
        if (node.meshIndex >= 0)
        {
            const String meshName =
                String{args.relativeOutFolder}
                    .AppendPath(GetNameForGLTFMesh(asset, node.meshIndex))
                    .AppendExtension("mesh");
            meshRefs[nodeIndex] = ToStringID(meshName);
        }

        for (u32 childIndex : node.children)
        {
            parents[childIndex] = nodeIndex;
        }

        nodeIndex++;
    }

    PrefabHeader header{};
    header.magic = PrefabMagic;
    header.version = PrefabVersion;
    header.nodeCount = n;
    header.stringTableSize = static_cast<u32>(stringTable.Size());

    const String outFileName = Assets::GetPath(String{args.relativeOutFolder}
                                                   .AppendPath(prefabName)
                                                   .AppendExtension("pfab"));

    File* file = gFileSystem.OpenFileWrite(outFileName);
    file->Write(&header, sizeof(header));
    file->Write(transforms.Data(), DataSize(transforms));
    file->Write(parents.Data(), DataSize(parents));
    file->Write(stringTableOffsets.Data(), DataSize(stringTableOffsets));
    file->Write(meshRefs.Data(), DataSize(meshRefs));
    file->Write(stringTable.Data(), DataSize(stringTable));
    gFileSystem.Close(file);

    LOG_INFO("Created prefab {} at {}\n", prefabName.Data(),
             outFileName.CStr());
}

static String GetOriginalTexPath(const GLTF::Asset& asset,
                                 const GLTFConvertArgs& args, u32 index)
{
    const i32 srcInd = asset.textures[index].source;
    const String& uri = asset.images[srcInd].uri;
    return String{args.inFile}.StripFileName().AppendPath(uri);
}

static String GetConvertedTexPath(const GLTF::Asset& asset,
                                  const GLTFConvertArgs& args, u32 index)
{
    const i32 srcInd = asset.textures[index].source;
    ASSERT(srcInd >= 0);
    // TODO: URI does not need to be specified, can come from buffer instead
    const String& uri = asset.images[srcInd].uri;
    ASSERT(!uri.Empty());
    // Don't support external URLs
    ASSERT(StringView{uri}.Find("data:") != 0);

    const String path = String{args.relativeOutFolder}
                            .AppendPath(uri)
                            .StripFileExtension()
                            .AppendExtension("dds");
    return path;
}

static constexpr TexType GetTexTypeFromSlot(TextureSlot slot)
{
    switch (slot)
    {
    case TextureSlot::BaseColor: return TexType::BaseColor;
    case TextureSlot::MetallicRoughness: return TexType::MetalRoughOcclusion;
    case TextureSlot::Normal: return TexType::Normal;
    case TextureSlot::Occlusion: return TexType::MetalRoughOcclusion;
    case TextureSlot::Emissive: return TexType::Emissive;
    default: return TexType::Unknown;
    }
}

static void ConvertGLTFMaterials(const GLTF::Asset& asset,
                                 const GLTFConvertArgs& args)
{
    // The value is not needed, but my hash table does not support non values
    HashTable<StringID, u8> convertedTextures{};

    auto convertAndSetTex = [&](MatHeader& header, TextureSlot slot,
                                u32 index) {
        const String dst = GetConvertedTexPath(asset, args, index);
        const StringID id = ToStringID(dst);
        if (convertedTextures.Find(id) == convertedTextures.end())
        {
            const String src =
                Assets::GetRawPath(GetOriginalTexPath(asset, args, index));
            gFileSystem.CreateDir(Assets::GetPath(dst.GetParentPath()));
            ConvertTex(src, Assets::GetPath(dst), GetTexTypeFromSlot(slot));
            convertedTextures.Insert(id, {});
        }
        header.textures[slot] = id;
    };

    u32 index = 0;
    for (const GLTF::Material& gltfMat : asset.materials)
    {
        MatHeader header{};
        header.magic = MaterialMagic;
        header.version = MaterialVersion;

        const GLTF::PBRMetallicRoughness pbrMetalRough =
            gltfMat.pbrMetallicRoughness;
        if (pbrMetalRough.baseColorTexture)
        {
            convertAndSetTex(header, TextureSlot::BaseColor,
                             pbrMetalRough.baseColorTexture->index);
        }
        if (pbrMetalRough.metallicRoughnessTexture)
        {
            convertAndSetTex(header, TextureSlot::MetallicRoughness,
                             pbrMetalRough.metallicRoughnessTexture->index);
        }
        if (gltfMat.normalTextureInfo)
        {
            convertAndSetTex(header, TextureSlot::Normal,
                             gltfMat.normalTextureInfo->index);
            header.normalScale = gltfMat.normalTextureInfo->scale;
        }
        if (gltfMat.occlusionTextureInfo)
        {
            convertAndSetTex(header, TextureSlot::Occlusion,
                             gltfMat.occlusionTextureInfo->index);
            header.occlusionStrength = gltfMat.occlusionTextureInfo->strength;
        }
        if (gltfMat.emissiveTexture)
        {
            convertAndSetTex(header, TextureSlot::Emissive,
                             gltfMat.emissiveTexture->index);
        }
        header.baseColorFactor = pbrMetalRough.baseColorFactor;
        header.metallicFactor = pbrMetalRough.metallicFactor;
        header.roughnessFactor = pbrMetalRough.roughnessFactor;
        header.emissiveFactor = gltfMat.emissiveFactor;
        header.alphaCutoff = gltfMat.alphaMode == GLTF::AlphaMode::Opaque
                                 ? 1.0f
                                 : gltfMat.alphaCutoff;
        header.shaderType = ShaderType::PBR;
        header.flags = 0;

        switch (gltfMat.alphaMode)
        {
        case GLTF::AlphaMode::Opaque:
        case GLTF::AlphaMode::Mask: header.blendMode = BlendMode::Opaque; break;
        case GLTF::AlphaMode::Blend: header.blendMode = BlendMode::Alpha; break;
        }

        if (gltfMat.doubleSided)
            header.flags |= Material::DoubleSided;

        header.nameLen = gltfMat.name.Size();

        const String matName = GetNameForGLTFMaterial(asset, index);
        const String outFile = Assets::GetPath(
            String{args.relativeOutFolder}.AppendPath(matName).AppendExtension(
                "matl"));

        File* file = gFileSystem.OpenFileWrite(outFile);
        file->Write(&header, sizeof(header));
        file->Write(gltfMat.name.CStr(), header.nameLen);
        gFileSystem.Close(file);

        LOG_INFO("Created material {} at {}", matName, outFile);

        index++;
    }
}

bool ConvertGLTF(const GLTFConvertArgs& args)
{
    Timer timer{};
    Optional<Asset> assetOpt = GLTF::Load(Assets::GetRawPath(args.inFile));
    timer.Tick();
    LOG_INFO("Loaded {} in {} seconds", args.inFile.Data(),
             timer.GetDeltaTime());

    if (!assetOpt)
    {
        LOG_ERROR("Failed to load GLTF at {}. Reason: {}", args.inFile,
                  GLTF::GetErrReason());
        return false;
    }
    GLTF::Asset asset = Move(*assetOpt);

    ConvertGLTFMeshes(asset, args);
    ConvertGLTFMaterials(asset, args);

    const String name = String{args.inFile}.GetFilenameNoExtension();

    ConvertGLTFNodes(asset, args, name);

    return true;
}

static constexpr DXGI_FORMAT GetFormatForTex(TexType type)
{
    switch (type)
    {
    case TexType::Unknown:
    case TexType::MetalRoughOcclusion: return DXGI_FORMAT_BC3_UNORM;
    case TexType::BaseColor:
    case TexType::Emissive: return DXGI_FORMAT_BC3_UNORM_SRGB;
    case TexType::Normal: return DXGI_FORMAT_BC5_UNORM;
    case TexType::HDR: return DXGI_FORMAT_BC6H_UF16;
    default: return DXGI_FORMAT_BC3_UNORM;
    }
}

static constexpr DirectX::TEX_FILTER_FLAGS GetFilterForTex(
    [[maybe_unused]] TexType type)
{
    return DirectX::TEX_FILTER_LINEAR;
}

bool ConvertTex(StringView inFile, StringView outFile, TexType type)
{
    using namespace DirectX;

    WString wInFile(static_cast<u32>(inFile.Size()), '\0');
    WString wOutFile(static_cast<u32>(outFile.Size()), '\0');
    Platform::ToWide(inFile.Data(), wInFile.Data(), wInFile.Size());
    Platform::ToWide(outFile.Data(), wOutFile.Data(), wOutFile.Size());

    char err[256];

    ScratchImage image;
    HRESULT hr;

    if (type != TexType::HDR)
    {
        const bool isColor =
            type == TexType::BaseColor || type == TexType::Emissive;
        hr = LoadFromWICFile(wInFile.Data(), WIC_FLAGS_IGNORE_SRGB, nullptr,
                             image);
        if (SUCCEEDED(hr) && isColor)
        {
            if (!image.OverrideFormat(MakeSRGB(image.GetMetadata().format)))
                hr = E_FAIL;
        }
    }
    else
    {
        TexMetadata metadata;
        hr = LoadFromHDRFile(wInFile.Data(), &metadata, image);
    }

    if (FAILED(hr))
    {
        HRToStr(hr, err, 256);
        LOG_ERROR("Failed to load file: {}", err);
        return false;
    }

    ScratchImage tImage;
    hr = GenerateMipMaps(*image.GetImage(0, 0, 0), GetFilterForTex(type), 0,
                         tImage);
    if (FAILED(hr))
    {
        HRToStr(hr, err, 256);
        LOG_ERROR("Failed to generate mipmaps: {}", err);
        return false;
    }

    image.Release();
    hr = Compress(tImage.GetImages(), tImage.GetImageCount(),
                  tImage.GetMetadata(), GetFormatForTex(type),
                  TEX_COMPRESS_DEFAULT, TEX_THRESHOLD_DEFAULT, image);
    if (FAILED(hr))
    {
        HRToStr(hr, err, 256);
        LOG_ERROR("Failed to compress texture: {}", err);
        return false;
    }

    hr = SaveToDDSFile(image.GetImages(), image.GetImageCount(),
                       image.GetMetadata(), DDS_FLAGS_NONE, wOutFile.CStr());
    if (FAILED(hr))
    {
        HRToStr(hr, err, 256);
        LOG_ERROR("Failed to save as DDS: {}", err);
        return false;
    }

    LOG_INFO("Created texture at {}", outFile);

    return true;
}

static constexpr u32 CubemapFaceCount = 6;
static constexpr Array<StringView, CubemapFaceCount> CubemapFaceNames{
    "px", "nx", "py", "ny", "pz", "nz"};

bool IsCubemapFaceTexture(StringView name)
{
    return Find(CubemapFaceNames.begin(), CubemapFaceNames.end(), name) !=
           CubemapFaceNames.end();
}

bool ConvertCubemap(StringView inFolder, StringView outFile)
{
    using namespace DirectX;

    char err[256];
    HRESULT hr;

    ScratchImage cube;
    TexMetadata faceMeta{};

    for (u32 face = 0; face < CubemapFaceCount; face++)
    {
        // TODO: Maybe other formats other than hdr?
        const String src =
            Assets::GetRawPath(String{inFolder}
                                   .AppendPath(CubemapFaceNames[face])
                                   .AppendExtension("hdr"));
        WString wSrc(static_cast<u32>(src.Size()), '\0');
        Platform::ToWide(src.CStr(), wSrc.Data(), wSrc.Size());

        TexMetadata metadata;
        ScratchImage faceImage;
        hr = LoadFromHDRFile(wSrc.Data(), &metadata, faceImage);
        if (FAILED(hr))
        {
            HRToStr(hr, err, 256);
            LOG_ERROR("Failed to load cubemap face {}: {}", src, err);
            return false;
        }

        if (face == 0)
        {
            if (metadata.width != metadata.height)
            {
                LOG_ERROR("Cubemap faces must be square");
                return false;
            }

            faceMeta = metadata;
            hr = cube.InitializeCube(metadata.format, metadata.width,
                                     metadata.height, 1, 1);
            if (FAILED(hr))
            {
                HRToStr(hr, err, 256);
                LOG_ERROR("Failed to initialize cubemap: {}", err);
                return false;
            }
        }
        else if (metadata.width != faceMeta.width ||
                 metadata.height != faceMeta.height ||
                 metadata.format != faceMeta.format)
        {
            LOG_ERROR("Cubemap face {} does not match the first face", src);
            return false;
        }

        const Image& srcImage = *faceImage.GetImage(0, 0, 0);
        const Image& dstImage = *cube.GetImage(0, face, 0);
        const usize rowBytes =
            metadata.width * BitsPerPixel(metadata.format) / 8;
        for (usize y = 0; y < metadata.height; y++)
        {
            memcpy(dstImage.pixels + y * dstImage.rowPitch,
                   srcImage.pixels + y * srcImage.rowPitch, rowBytes);
        }
    }

    ScratchImage mipped;
    hr = GenerateMipMaps(cube.GetImages(), cube.GetImageCount(),
                         cube.GetMetadata(), TEX_FILTER_LINEAR, 0, mipped);
    if (FAILED(hr))
    {
        HRToStr(hr, err, 256);
        LOG_ERROR("Failed to generate mipmaps: {}", err);
        return false;
    }

    ScratchImage compressed;
    // Not ideal format, but the ideal compression format takes ages
    hr = Convert(mipped.GetImages(), mipped.GetImageCount(),
                 mipped.GetMetadata(), DXGI_FORMAT_R11G11B10_FLOAT,
                 TEX_FILTER_DEFAULT, TEX_THRESHOLD_DEFAULT, compressed);
    if (FAILED(hr))
    {
        HRToStr(hr, err, 256);
        LOG_ERROR("Failed to compress cubemap: {}", err);
        return false;
    }

    WString wOutFile(static_cast<u32>(outFile.Size()), '\0');
    Platform::ToWide(outFile.Data(), wOutFile.Data(), wOutFile.Size());

    hr = SaveToDDSFile(compressed.GetImages(), compressed.GetImageCount(),
                       compressed.GetMetadata(), DDS_FLAGS_NONE,
                       wOutFile.CStr());
    if (FAILED(hr))
    {
        HRToStr(hr, err, 256);
        LOG_ERROR("Failed to save as DDS: {}", err);
        return false;
    }

    LOG_INFO("Created cubemap at {}", outFile);

    return true;
}

} // namespace Assets
