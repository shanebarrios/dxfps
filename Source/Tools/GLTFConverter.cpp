#include "GLTFConverter.h"

#include "Core/Logger.h"
#include "Graphics/GraphicsDevice.h"

DynArray<Mesh> LoadAndConvertMeshes(StringView path)
{
    Optional<GLTF::Asset> assetOpt = GLTF::Load(path);
    if (!assetOpt)
    {
        LOG_ERROR("Failed to load GLTF file at %s", path);
        return {};
    }
    GLTF::Asset asset = Move(*assetOpt);

    DynArray<Mesh> meshes{};
    meshes.Reserve(asset.meshes.Size());

    DynArray<u16> indices{};
    DynArray<Vertex> vertices{};
    for (const GLTF::Mesh& gltfMesh : asset.meshes)
    {
        Mesh mesh{};
        mesh.submeshes.Reserve(gltfMesh.primitives.Size());
        indices.Clear();
        vertices.Clear();

        for (const GLTF::Primitive& primitive : gltfMesh.primitives)
        {
            Submesh submesh{};
            submesh.indexBegin = 0;
            submesh.indexCount = asset.accessors[primitive.indices].count;

            const u32 vertexBegin = static_cast<u32>(vertices.Size());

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
                    Vertex vertex{};
                    vertex.pos = pos;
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
                        vertices[vertexBegin + i].uvX = uv.x;
                        vertices[vertexBegin + i].uvY = uv.y;
                    });
            }

            mesh.submeshes.Append(Move(submesh));
        }

        meshes.AppendInPlace(Move(mesh));
    }

    return meshes;
}
