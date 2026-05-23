#pragma once
#include "Graphics/Camera.h"
#include "Graphics/RenderCommon.h"
#include "Lib/HashTable.h"
#include "Lib/String.h"

using MeshViewIndex = u32;
using RenderObjectIndex = u32;

struct Object
{
    MeshIndex mesh; //
    Math::Mat4 transform;
};

// Flattended representation of 1 submesh of object
struct RenderObject
{
    MeshViewIndex mesh;
    MaterialIndex material;
    Math::Mat4 transform;
};

struct PassObject
{
    MeshViewIndex mesh;
    MaterialIndex material;
    RenderObjectIndex renderObject;
};

struct ObjectSortKey
{
    u32 objectIndex;
    u64 sortKey;
};

union PipelineKey {
    struct
    {
        bool doubleSided : 1;
        BlendMode blendMode : 2;
    };
    u16 value;
};

struct IndirectBatch
{
    PipelineKey pipeline;
    MeshIndex mesh;
    MaterialIndex material;
    u32 first;
    u32 count;
};

struct MeshView
{
    u32 firstVertex;
    u32 firstIndex;
    u32 indexCount;
};

struct Multibatch
{
    u32 first;
    u32 count;
};

enum class PassType
{
    Main
};

struct MeshPass
{
    DynArray<Multibatch> multibatches;
    DynArray<IndirectBatch> indirectBatches;
    DynArray<ObjectSortKey> sortedObjects;
    DynArray<PassObject> objects;

    Graphics::GPUBuffer* instanceBuffer;

    void Init();
    void Shutdown();
};

class Timer;

class Scene
{
  public:
    void Init();

    void Shutdown();

    void Update(const Timer& timer);

    void LoadPrefab(StringView path);

    Pair<MaterialIndex, Material&> CreateMaterial(StringID name);

    void Build();

    friend class TestApp;

  private:
    MeshIndex LoadMesh(StringID pathId);

    void MergeMeshes();

    MaterialIndex LoadMaterial(StringID pathId);

    Graphics::Texture* LoadTexture(StringID pathID);

    void InitPass(MeshPass& pass);

  private:
    MeshPass mMainPass{};
    DynArray<Object> mObjects{};
    DynArray<RenderObject> mRenderObjects{};
    DynArray<Material> mMaterials{};
    DynArray<Mesh> mMeshes{};
    DynArray<MeshView> mMegaMeshViews{};

    Camera mCamera{};
    Float4 mAmbientLight{0.2f, 0.2f, 0.2f, 1.0f};
    StaticArr<Light, MAX_LIGHTS> mLights{};

    Graphics::GPUBuffer* mMegaVertexBuffer{};
    Graphics::GPUBuffer* mMegaIndexBuffer{};

    Graphics::GPUBuffer* mObjectBuffer{};
    Graphics::GPUBuffer* mMaterialBuffer{};

    HashTable<StringID, MaterialIndex> mMaterialMap{};
    HashTable<StringID, MeshIndex> mMeshMap{};
    HashTable<StringID, Graphics::Texture*> mTextureMap{};
    HashTable<StringID, String>
        mInternedPaths{}; // TODO: Move this somewhere else
    HashTable<MeshIndex, MeshViewIndex>
        mMegaMeshViewMap{}; // Maps mesh index -> index of first submesh view of
                            // that corresponding mesh within the mega buffers
};
