#pragma once
#include "Graphics/Camera.h"
#include "Graphics/Mesh.h"
#include "Graphics/RenderCommon.h"
#include "Lib/HashTable.h"
#include "Lib/String.h"

class Timer;

namespace Graphics
{
using RenderObjectIndex = u32;

struct SubmeshIndex
{
    MeshIndex mesh;
    u32 submesh;

    bool operator==(const SubmeshIndex&) const = default;
    bool operator!=(const SubmeshIndex&) const = default;
};

struct Object
{
    MeshIndex mesh;
    Math::Mat4 transform;
};

// Flattended representation of 1 submesh of object
struct RenderObject
{
    SubmeshIndex submesh;
    MaterialIndex material;
    Math::Mat4 transform;
};

struct PassObject
{
    SubmeshIndex submesh;
    MaterialIndex material;
    RenderObjectIndex renderObject;
};

struct ObjectSortKey
{
    u32 objectIndex;
    u64 sortKey;
};

struct Batch
{
    PipelineKey pipeline;
    SubmeshIndex submesh;
    MaterialIndex material;
    u32 first;
    u32 count;
};

struct Multibatch
{
    u32 first;
    u32 count;
};

struct MeshPass
{
    PassType type;
    DynArray<Multibatch> multibatches;
    DynArray<Batch> indirectBatches;
    DynArray<ObjectSortKey> sortedObjects;
    DynArray<PassObject> objects;

    Graphics::GPUBuffer* instanceBuffer;

    void Init();
    void Shutdown();
};

class RenderWorld
{
  public:
    void Init();

    void Shutdown();

    void Update(const Timer& timer);

    void LoadPrefab(StringView path);

    Pair<MaterialIndex, Material&> CreateMaterial(StringID name);

    void Build();

    friend class Renderer;

  private:
    MeshIndex LoadMesh(StringID pathId);

    MaterialIndex LoadMaterial(StringID pathId);

    Graphics::Texture* LoadTexture(StringID pathID);

    void InitPass(MeshPass& pass);

  private:
    MeshPass mMainPass{};
    MeshPass mShadowPass{};
    DynArray<Object> mObjects{};
    DynArray<RenderObject> mRenderObjects{};
    DynArray<Material> mMaterials{};
    DynArray<Graphics::Mesh> mMeshes{};

    Camera mCamera{};
    Float4 mAmbientLight{0.05f, 0.05f, 0.0385f, 1.0f};
    StaticArr<Light, MAX_LIGHTS> mLights{};

    Graphics::GPUBuffer* mObjectBuffer{};
    Graphics::GPUBuffer* mMaterialBuffer{};

    HashTable<StringID, MaterialIndex> mMaterialMap{};
    HashTable<StringID, MeshIndex> mMeshMap{};
    HashTable<StringID, Graphics::Texture*> mTextureMap{};
    HashTable<StringID, String>
        mInternedPaths{}; // TODO: Move this somewhere else
};

} // namespace Graphics
inline Graphics::RenderWorld gRenderWorld;
