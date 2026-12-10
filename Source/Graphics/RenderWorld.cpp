#include "Graphics/RenderWorld.h"
#include "Core/AssetManager.h"
#include "Core/Input.h"
#include "Core/Logger.h"
#include "Graphics/GraphicsDevice.h"
#include "Graphics/Renderer.h"
#include "Lib/Timer.h"

namespace Graphics
{
static constexpr usize MaxCommands = 1000;
static constexpr usize MaxObjects = 1000;
static constexpr usize MaxMaterials = 1000;

void MeshPass::Init()
{
    for (Graphics::GPUBuffer& buf : instanceBuffer)
    {
        gGraphicsDevice.CreateBuffer(
            {.size = sizeof(InstanceData) * MaxObjects,
             .stride = sizeof(InstanceData),
             .viewFlags = Graphics::BufferView_Srv,
             .access = Graphics::BufferAccess::GPUUpload},
            buf);
    }
}

void MeshPass::Shutdown()
{
    for (Graphics::GPUBuffer& buf : instanceBuffer)
    {
        gGraphicsDevice.DestroyBuffer(buf);
    }
}

void RenderWorld::Init()
{
    AssetHandle<Material> material = gAssetManager.Create<Material>("default");
    material->baseColorFactors = {0.5f, 0.5f, 0.5f, 1.0f};

    gGraphicsDevice.CreateBuffer({.size = sizeof(ObjectData) * MaxObjects,
                                  .stride = sizeof(ObjectData),
                                  .viewFlags = Graphics::BufferView_Srv,
                                  .access = Graphics::BufferAccess::GPUUpload},
                                 mObjectBuffer);
    gGraphicsDevice.CreateBuffer({.size = sizeof(ShaderMaterial) * MaxMaterials,
                                  .stride = sizeof(ShaderMaterial),
                                  .viewFlags = Graphics::BufferView_Srv,
                                  .access = Graphics::BufferAccess::GPUUpload},
                                 mMaterialBuffer);

    mMainPass.type = PassType::Main;
    mMainPass.Init();
    mShadowPass.type = PassType::Shadow;
    mShadowPass.Init();

    // const auto dir = Math::Normalized({0.3f, -0.7f, -0.05f});
    // mLights.Append(Light{.type = LightType::Directional,
    //  .color = {1.0f, 1.0f, 1.0f},
    //  .direction = dir});
    mLights.Append(Light{.type = LightType::Point,
              .color = {30.0f, 23.2f, 16.8f},
                         .position = {0.0f, 6.0f, 10.0f}});
}
void RenderWorld::Shutdown()
{
    mMainPass.Shutdown();
    mShadowPass.Shutdown();
    gGraphicsDevice.DestroyBuffer(mObjectBuffer);
    gGraphicsDevice.DestroyBuffer(mMaterialBuffer);

    for (auto& handle : mPrefabInstances)
    {
        gAssetManager.Release(handle);
    }
    gAssetManager.Release(mRadianceCubemap);
}

void RenderWorld::Update(const Timer& timer)
{
    constexpr float sens = 0.05f;
    constexpr float speed = 5.0f;
    const float dYaw = -Input::GetDeltaMouseX() * sens;
    const float dPitch = -Input::GetDeltaMouseY() * sens;

    float input[3]{};
    if (Input::IsPressed(KeyCode::W))
        input[2] += 1.0f;
    if (Input::IsPressed(KeyCode::S))
        input[2] -= 1.0f;
    if (Input::IsPressed(KeyCode::A))
        input[0] -= 1.0f;
    if (Input::IsPressed(KeyCode::D))
        input[0] += 1.0f;
    if (Input::IsPressed(KeyCode::Space))
        input[1] += 1.0f;
    if (Input::IsPressed(KeyCode::Ctrl))
        input[1] -= 1.0f;

    // OK because 1.0f - 1.0f is guaranteed to be 0.0f
    if (input[0] != 0.0f || input[2] != 0.0f)
    {
        const float norm =
            Math::Sqrt(input[0] * input[0] + input[2] * input[2]);
        input[0] /= norm;
        input[2] /= norm;
    }
    const float factor = speed * timer.GetDeltaTime();
    auto basis = mCamera.GetBasis();

    const Math::Dir3 translate =
        (input[0] * factor * basis.x) +
        (input[1] * factor * Math::Dir3{0.0, 1.0f, 0.0f}) +
        (input[2] * factor * basis.z);

    mCamera.SetPos(mCamera.GetPos() + translate);
    mCamera.Rotate(dYaw, dPitch);

    //mLights[0].position = {4.0f * Math::Sin(timer.GetTotalTime() * 0.5f), 5.0f, 4.0f * Math::Cos(timer.GetTotalTime() * 0.5f)};
}

void RenderWorld::Build()
{
    mMainPass.objects.Clear();
    mShadowPass.objects.Clear();

    const auto frustum = Math::Frustum::FromViewProj(mCamera.GetWorldToProj());

    for (RenderObjectIndex i = 0; i < mRenderObjects.Size(); i++)
    {
        const RenderObject& ro = mRenderObjects[i];

        const Math::AABB aabb = Math::TransformAABB(
            ro.submesh.mesh->submeshes[ro.submesh.submesh].aabb, ro.transform);

        if (Math::Intersects(frustum, aabb))
        {
            mMainPass.objects.Append({ro.submesh, ro.material, i});
        }

        if (ro.material->flags & Material::CastsShadow)
        {
            mShadowPass.objects.Append({ro.submesh, ro.material, i});
        }
    }

    ObjectData* mappedObjects =
        reinterpret_cast<ObjectData*>(mObjectBuffer.mapped);
    for (usize i = 0; i < mRenderObjects.Size(); i++)
    {
        mappedObjects[i].transform = mRenderObjects[i].transform;
        mappedObjects[i].vertexBufferIndices =
            mRenderObjects[i].submesh.mesh->GetDescriptorIndices();
    }

    UpdateShaderMaterials();

    InitPass(mMainPass);
    InitPass(mShadowPass);
}

void RenderWorld::InstantiatePrefab(StringID name,
                                    const Math::Mat4& rootTransform)
{
    AssetHandle<Prefab> prefab = gAssetManager.LoadOrGet<Prefab>(name);

    const u32 n = static_cast<u32>(prefab->nodes.Size());

    ArenaScope arena = gMemorySystem.GetScratch();
    auto* worldTransforms = arena.AllocateArr<Math::Mat4>(n);

    for (u32 i = 0; i < n; i++)
    {
        const PrefabNode& node = prefab->nodes[i];
        worldTransforms[i] =
            node.parent == -1
                ? node.localTransform * rootTransform
                : node.localTransform * worldTransforms[node.parent];
    }

    for (u32 i = 0; i < n; i++)
    {
        if (!prefab->nodes[i].mesh)
            continue;

        const Mesh& mesh = *prefab->nodes[i].mesh;
        for (u32 submesh = 0; submesh < mesh.submeshes.Size(); submesh++)
        {
            RenderObject ro{};
            ro.submesh = {prefab->nodes[i].mesh, submesh};
            ro.material = mesh.submeshes[submesh].material;
            ro.transform = worldTransforms[i];
            mRenderObjects.Append(ro);
        }
    }

    mPrefabInstances.Append(prefab);
}

void RenderWorld::SetRadianceCubemap(StringID name) 
{
    gAssetManager.Release(mRadianceCubemap);
    mRadianceCubemap = gAssetManager.LoadOrGet<Texture>(name);
}

void RenderWorld::InitPass(MeshPass& pass)
{
    pass.sortedObjects.Clear();
    pass.indirectBatches.Clear();
    pass.multibatches.Clear();

    union SortKey {
        struct
        {
            u64 depth : 14;
            u64 submesh : 6;
            u64 mesh : 16;
            u64 material : 16;
            u64 pipeline : 11;
            u64 transparent : 1;
        } bits;
        u64 value;
    };

    pass.sortedObjects.Reserve(pass.objects.Size());
    u32 i = 0;
    auto getPipelineKey = [&](const Material& mat) -> PipelineKey {
        PipelineKey key{};
        key.bits.doubleSided = (mat.flags & Material::DoubleSided) ? 1 : 0;
        key.bits.blendMode = mat.blendMode;
        key.bits.shaderType = mat.shaderType;
        key.bits.passType = pass.type;
        key.bits.alphaTested = mat.IsAlphaTested() ? 1 : 0;
        return key;
    };

    for (PassObject& obj : pass.objects)
    {
        const Material& mat = *obj.material;

        const SortKey sortKey = {
            .bits = {
                .depth = 0,
                .submesh = obj.submesh.submesh,
                .mesh = obj.submesh.mesh.index,
                .material = obj.material.index,
                .pipeline = gRenderer.GetPipeline(getPipelineKey(mat)),
                .transparent = mat.blendMode != BlendMode::Opaque,
            }};

        ASSERT(sortKey.bits.pipeline != 0);

        ObjectSortKey objSort{};
        objSort.objectIndex = i;
        objSort.sortKey = sortKey.value;
        pass.sortedObjects.Append(objSort);
        i++;
    }

    InsertionSort(pass.sortedObjects.begin(), pass.sortedObjects.end(),
                  [](const ObjectSortKey& o1, const ObjectSortKey& o2) {
                      if (o1.sortKey < o2.sortKey)
                          return true;
                      else if (o1.sortKey == o2.sortKey)
                          return o1.objectIndex < o2.objectIndex;
                      else
                          return false;
                  });

    if (pass.objects.Empty())
        return;

    const PassObject& firstObj =
        pass.objects[pass.sortedObjects.Front().objectIndex];

    Batch firstBatch{};
    firstBatch.pipeline = getPipelineKey(*firstObj.material);
    firstBatch.first = 0;
    firstBatch.count = 0;
    firstBatch.submesh = firstObj.submesh;
    firstBatch.material = firstObj.material;
    pass.indirectBatches.Append(firstBatch);

    i = 0;
    for (const ObjectSortKey& objSort : pass.sortedObjects)
    {
        const PassObject& obj = pass.objects[objSort.objectIndex];
        const SubmeshIndex prevMesh = pass.indirectBatches.Back().submesh;
        AssetHandle<Material> prevMaterial =
            pass.indirectBatches.Back().material;
        if (obj.submesh == prevMesh && obj.material == prevMaterial)
        {
            pass.indirectBatches.Back().count++;
        }
        else
        {
            Batch batch{};
            batch.pipeline = getPipelineKey(*obj.material);
            batch.first = i;
            batch.count = 1;
            batch.submesh = obj.submesh;
            batch.material = obj.material;
            pass.indirectBatches.Append(batch);
        }
        i++;
    }

    pass.multibatches.Append({.first = 0, .count = 0});

    i = 0;
    for (const Batch& batch : pass.indirectBatches)
    {
        const Batch& cmpBatch =
            pass.indirectBatches[pass.multibatches.Back().first];
        if (batch.pipeline.value == cmpBatch.pipeline.value)
        {
            pass.multibatches.Back().count++;
        }
        else
        {
            pass.multibatches.Append({.first = i, .count = 1});
        }
        i++;
    }

    auto* mappedInstances = reinterpret_cast<InstanceData*>(
        pass.instanceBuffer[gGraphicsDevice.GetFrameIndex()].mapped);

    for (i = 0; i < pass.sortedObjects.Size(); i++)
    {
        const PassObject& obj = pass.objects[pass.sortedObjects[i].objectIndex];
        mappedInstances[i].objectIndex = obj.renderObject;
    }
}

void RenderWorld::UpdateShaderMaterials() 
{
    ShaderMaterial* mappedMaterials =
        reinterpret_cast<ShaderMaterial*>(mMaterialBuffer.mapped);
    gAssetManager.GetPool<Material>().ForEach([&](u32 i, Material& mat) {
        if (!mat.IsDirty())
            return;
        ShaderMaterial& shaderMat = mappedMaterials[i];
        shaderMat.baseColorFactors = mat.baseColorFactors;
        shaderMat.occRoughMetalNormalFactors = mat.occRoughMetalNormalFactors;
        shaderMat.baseColorTex = mat.baseColorTex
                                     ? mat.baseColorTex->GetSRVIndex()
                                     : INVALID_TEX_INDEX;
        shaderMat.occRoughMetalTex = mat.occRoughMetalTex
                                         ? mat.occRoughMetalTex->GetSRVIndex()
                                         : INVALID_TEX_INDEX;
        shaderMat.normalTex =
            mat.normalTex ? mat.normalTex->GetSRVIndex() : INVALID_TEX_INDEX;
        shaderMat.uvScale = mat.uvScale;
        shaderMat.uvTranslate = mat.uvTranslate;
        shaderMat.alphaCompare = mat.alphaCompare;
        const float r = (mat.ior - 1.0f) / (mat.ior + 1.0f);
        shaderMat.f0 = r * r;
        shaderMat.sssStrength = mat.sssStrength;
        mat.ClearDirty();
    });
}
} // namespace Graphics
