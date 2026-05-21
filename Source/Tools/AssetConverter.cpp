#include "Tools/AssetConverter.h"
#include "Assets/AssetLib.h"
#include "Core/File.h"
#include "Lib/Array.h"
#include "Lib/DynArray.h"
#include "Tools/GLTFLoader.h"
#include <iostream>

namespace Assets
{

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

static void ConvertGLTFMeshes(const GLTF::Asset& asset,
                              StringView cookedAssetsDir,
                              StringView relativeOutFolder)
{
    DynArray<u16> indices{};
    DynArray<VertexPosNormUV32F> vertices{};

    u32 meshIndex = 0;
    for (const GLTF::Mesh& gltfMesh : asset.meshes)
    {
        const String meshName = GetNameForGLTFMesh(asset, meshIndex);
        DynArray<SubmeshRecord> submeshes{};
        submeshes.Reserve(gltfMesh.primitives.Size());

        for (const GLTF::Primitive& primitive : gltfMesh.primitives)
        {
            const u32 vertexBegin = static_cast<u32>(vertices.Size());

            SubmeshRecord submesh{};
            submesh.indexBegin = static_cast<u32>(indices.Size());
            submesh.indexCount = asset.accessors[primitive.indices].count;
            submesh.materialPath = StringID{};

            const GLTF::Accessor& indexAccessor =
                asset.accessors[primitive.indices];
            indices.Reserve(indices.Size() + indexAccessor.count);
            GLTF::IterateAccessor<u16>(asset, indexAccessor, [&](u16 index) {
                indices.Append(index);
            });

            const GLTF::Accessor& posAccessor =
                asset.accessors[primitive.position];
            vertices.Resize(vertices.Size() + posAccessor.count);
            GLTF::IterateAccessorWithIndex<Float3>(
                asset, posAccessor, [&](Float3 pos, usize i) {
                    VertexPosNormUV32F vertex{};
                    vertex.position = pos;
                    vertices[vertexBegin + i] = vertex;
                });

            if (primitive.normal != -1)
            {
                const GLTF::Accessor& normalAccessor =
                    asset.accessors[primitive.normal];
                GLTF::IterateAccessorWithIndex<Float3>(
                    asset, normalAccessor, [&](Float3 n, usize i) {
                        vertices[vertexBegin + i].normal = n;
                    });
            }

            if (primitive.uv0 != -1)
            {
                const GLTF::Accessor& uvAccessor =
                    asset.accessors[primitive.uv0];
                GLTF::IterateAccessorWithIndex<Float2>(
                    asset, uvAccessor, [&](Float2 uv, usize i) {
                        vertices[vertexBegin + i].uv = uv;
                    });
            }

            for (u32 i = submesh.indexBegin; i < indices.Size(); i += 3)
            {
                // GLTF uses a different winding order than the engine
                Swap(indices[i + 1], indices[i + 2]);
            }
            submeshes.Append(submesh);
        }

        MeshHeader header{};
        header.magic = MeshMagic;
        header.version = MeshVersion;
        header.vertexBufferSize = DataSize(vertices);
        header.indexBufferSize = DataSize(indices);
        header.submeshCount = static_cast<u32>(submeshes.Size());
        header.vertexFormat = VertexFormat::PosNormUV32F;
        header.indexSize = 2;

        const String outFile = String{cookedAssetsDir}
                                   .AppendPath(relativeOutFolder)
                                   .AppendPath(meshName)
                                   .AppendExtension("mesh");

        File* file = gFileSystem.OpenFileWrite(outFile);
        file->Write(&header, sizeof(header));
        file->Write(submeshes.Data(), DataSize(submeshes));
        file->Write(vertices.Data(), header.vertexBufferSize);
        file->Write(indices.Data(), header.indexBufferSize);
        gFileSystem.Close(file);

        indices.Clear();
        vertices.Clear();
        meshIndex++;
    }
}

static void ConvertGLTFNodes(const GLTF::Asset& asset,
                             StringView cookedAssetsDir,
                             StringView relativeOutFolder,
                             StringView prefabName)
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
        Math::Mat4Cpy(node.transform, transforms[nodeIndex].Data());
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
                String{relativeOutFolder}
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

    const String outFileName = String{cookedAssetsDir}
                                   .AppendPath(relativeOutFolder)
                                   .AppendPath(prefabName)
                                   .AppendExtension("pfab");

    File* file = gFileSystem.OpenFileWrite(outFileName);
    file->Write(&header, sizeof(header));
    file->Write(transforms.Data(), DataSize(transforms));
    file->Write(parents.Data(), DataSize(parents));
    file->Write(stringTableOffsets.Data(), DataSize(stringTableOffsets));
    file->Write(meshRefs.Data(), DataSize(meshRefs));
    file->Write(stringTable.Data(), DataSize(stringTable));
    gFileSystem.Close(file);
}

bool ConvertGLTF(StringView inFile, StringView cookedAssetsDir,
                 StringView relativeOutDir)
{
    Optional<GLTF::Asset> assetOpt = GLTF::Load(inFile);
    if (!assetOpt)
    {
        std::cerr << "Failed to load GLTF at " << inFile;
        return false;
    }
    GLTF::Asset asset = Move(*assetOpt);

    ConvertGLTFMeshes(asset, cookedAssetsDir, relativeOutDir);

    const String name = String{inFile}.GetFilenameNoExtension();

    ConvertGLTFNodes(asset, cookedAssetsDir, relativeOutDir, name);

    return true;
}
} // namespace Assets
