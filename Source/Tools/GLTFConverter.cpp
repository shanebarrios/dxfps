#include "GLTFConverter.h"

#include "Core/Logger.h"
#include "Graphics/GraphicsHelpers.h"
#include "Lib/Algorithm.h"
#include "Tools/GLTFLoader.h"

static constexpr u32 ConvertGLTFIndex(u32 i)
{
    return i + 1;
}

static constexpr u32 ConvertGLTFIndex(i32 i)
{
    return (i >= 0) ? i + 1 : 0;
}

static DynArray<Mesh> LoadGLTFMeshes(const GLTF::Asset& asset)
{
    DynArray<Mesh> meshes{};

    meshes.Reserve(asset.meshes.Size() + 1);
    // Null mesh
    meshes.Append({});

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
            submesh.indexBegin = static_cast<u32>(indices.Size());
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

        for (usize i = 0; i < indices.Size(); i += 3)
        {
            Swap(indices[i + 1], indices[i + 2]);
        }

        mesh.buffers = Graphics::UploadMeshData(vertices, indices);
        meshes.AppendInPlace(Move(mesh));
    }

    return meshes;
}

static void LoadSceneNode(DynArray<SceneNode>& nodes, const GLTF::Asset& asset,
                          u32 gltfIndex)
{
    const u32 nodeIndex = ConvertGLTFIndex(gltfIndex);
    const GLTF::Node& gltfNode = asset.nodes[gltfIndex];

    SceneNode& node = nodes[nodeIndex];
    node.meshIndex = ConvertGLTFIndex(gltfNode.meshIndex);
    node.localTransform = node.worldTransform = gltfNode.transform;

    if (!gltfNode.children.Empty())
        node.firstChildIndex = ConvertGLTFIndex(gltfNode.children[0]);

    u32 prevChildIndex = 0;

    for (u32 gltfChildIndex : gltfNode.children)
    {
        const u32 childIndex = ConvertGLTFIndex(gltfChildIndex);

        SceneNode& child = nodes[childIndex];
        LoadSceneNode(nodes, asset, gltfChildIndex);
        child.worldTransform = child.worldTransform * node.worldTransform;

        if (prevChildIndex)
            nodes[prevChildIndex].nextSiblingIndex = childIndex;

        prevChildIndex = childIndex;
    }
    // NOTE: The last child with have nextSiblingIndex set to 0 automatically
}

static DynArray<SceneNode> LoadSceneNodes(const GLTF::Asset& asset)
{
    DynArray<SceneNode> nodes(asset.nodes.Size() + 1);

    const u32 rootScene = asset.defaultScene >= 0 ? asset.defaultScene : 0;
    const GLTF::Scene& gltfScene = asset.scenes[rootScene];

    u32 prevIndex = 0;

    for (u32 gltfIndex = 0; gltfIndex < gltfScene.nodes.Size(); gltfIndex++)
    {
        LoadSceneNode(nodes, asset, gltfIndex);
        const u32 index = ConvertGLTFIndex(gltfIndex);

        nodes[index].parentIndex = 0;

        if (prevIndex)
            nodes[prevIndex].nextSiblingIndex = index;

        prevIndex = index;
    }

    return nodes;
}

Scene LoadAndConvertGLTF(StringView path)
{
    Optional<GLTF::Asset> assetOpt = GLTF::Load(path);
    if (!assetOpt)
    {
        LOG_ERROR("Failed to load GLTF file at %s", path);
        return {};
    }
    GLTF::Asset asset = Move(*assetOpt);

    const u32 rootScene = asset.defaultScene >= 0 ? asset.defaultScene : 0;

    Scene scene{};
    scene.nodes = LoadSceneNodes(asset);
    scene.meshes = LoadGLTFMeshes(asset);
    scene.firstNode = ConvertGLTFIndex(asset.scenes[rootScene].nodes[0]);

    // First of each is "null"

    return scene;
}
