#pragma once
#include "Graphics/Camera.h"
#include "Graphics/Mesh.h"
#include "Graphics/Prefab.h"
#include "Graphics/RenderCommon.h"
#include "Lib/HashTable.h"
#include "Lib/String.h"

class Timer;

namespace Graphics
{
using RenderObjectIndex = u32;

struct SubmeshIndex
{
    AssetHandle<Gfx::Mesh> mesh;
    u32 submesh;

    bool operator==(const SubmeshIndex&) const = default;
    bool operator!=(const SubmeshIndex&) const = default;
};

// Flattended representation of 1 submesh of object
struct RenderObject
{
    SubmeshIndex submesh;
    AssetHandle<Material> material;
    Math::Mat4 transform;
};

struct PassObject
{
    SubmeshIndex submesh;
    AssetHandle<Material> material;
    RenderObjectIndex renderObject;
    float depth;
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
    AssetHandle<Material> material;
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
};

struct ShadowPass : public MeshPass
{
    Math::Mat4 viewProj;
    Math::Frustum frustum;
    u32 lightIndex;
    u32 faceIndex;
    Descriptor depthTex;
};

class RenderWorld
{
  public:
    void Init();

    void Shutdown();

    void Update(const Timer& timer);

    void Build();

    void SetRadianceCubemap(StringID name, float exposure);

    // TODO: Return handle, allowing ability to update these at run time. Maybe
    // integration with ECS.
    void InstantiatePrefab(StringID name, const Math::Mat4& rootTransform);

    void InitCamera(const CameraSpec& spec);

    void AddPointLight(Float3 color, Float3 position);

    // Radians
    void AddSpotLight(Float3 color, Float3 position, Float3 dir,
                      float innerTheta, float outerTheta);

    Camera& GetCamera() { return mCamera; }

    friend class Renderer;

  private:
    void InitPass(MeshPass& pass);

    void UpdateShaderMaterials();

  private:
    MeshPass mMainPass{};
    MeshPass mTransparentPass{};
    DynArray<ShadowPass> mShadowPasses{};

    DynArray<RenderObject> mRenderObjects{};

    Camera mCamera{};
    Float4 mAmbientLight{0.1f, 0.1f, 0.07f, 1.0f};
    StaticArr<Light, MAX_LIGHTS> mLights{};

    Graphics::GPUBuffer mObjectBuffer{};
    Graphics::GPUBuffer mMaterialBuffer{};
    Array<Graphics::GPUBuffer, FramesInFlight> mInstanceBuffer{};
    usize mTotalInstanceCount = 0;

    DynArray<AssetHandle<Prefab>> mPrefabInstances{};
    AssetHandle<Texture> mRadianceCubemap{};
    float mEnvironmentExposure = 0.0f;
};

} // namespace Graphics
inline Graphics::RenderWorld gRenderWorld;
