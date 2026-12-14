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
static constexpr usize MaxInstances = 10000;
static constexpr usize MaxMaterials = 1000;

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

    for (Graphics::GPUBuffer& buf : mInstanceBuffer)
    {
        gGraphicsDevice.CreateBuffer(
            {.size = sizeof(InstanceData) * MaxInstances,
             .stride = sizeof(InstanceData),
             .viewFlags = Graphics::BufferView_Srv,
             .access = Graphics::BufferAccess::GPUUpload},
            buf);
    }

    mMainPass.type = PassType::Main;
    mTransparentPass.type = PassType::Transparent;
}

void RenderWorld::InitCamera(const CameraSpec& spec) 
{
    mCamera.Init(spec);
}

void RenderWorld::Shutdown()
{
    gGraphicsDevice.DestroyBuffer(mObjectBuffer);
    gGraphicsDevice.DestroyBuffer(mMaterialBuffer);

    for (Graphics::GPUBuffer& buf : mInstanceBuffer)
    {
        gGraphicsDevice.DestroyBuffer(buf);
    }

    for (Light& light : mLights)
    {
        gGraphicsDevice.DestroyTexture(light.depthTex);
    }

    for (auto& handle : mPrefabInstances)
    {
        gAssetManager.Release(handle);
    }
    gAssetManager.Release(mRadianceCubemap);
}

void RenderWorld::Update(const Timer& timer)
{
    constexpr float sens = 0.05f;
    constexpr float speed = 1.0f;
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

    // mLights[0].position = {4.0f * Math::Sin(timer.GetTotalTime() *
    // 0.5f), 5.0f, 4.0f * Math::Cos(timer.GetTotalTime() * 0.5f)};
}

void RenderWorld::AddPointLight(Float3 color, Float3 position)
{
    static constexpr Array<Float3, 6> cubeDirs = {{{1.0f, 0.0f, 0.0f},
                                                   {-1.0f, 0.0f, 0.0f},
                                                   {0.0f, 1.0f, 0.0f},
                                                   {0.0f, -1.0f, 0.0f},
                                                   {0.0f, 0.0f, 1.0f},
                                                   {0.0f, 0.0f, -1.0f}}};
    static constexpr Array<Float3, 6> upDirs = {{{0.0f, 1.0f, 0.0f},
                                                 {0.0f, 1.0f, 0.0f},
                                                 {0.0f, 0.0f, -1.0f},
                                                 {0.0f, 0.0f, 1.0f},
                                                 {0.0f, 1.0f, 0.0f},
                                                 {0.0f, 1.0f, 0.0f}}};

    mLights.Append({});

    Light& light = mLights.Back();
    light.type = LightType::Point;
    light.color = color;
    light.position = position;

    const TextureDesc shadowMapDesc{
        .resourceDesc = {.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D,
                         .Alignment = 0,
                         .Width = 1024,
                         .Height = 1024,
                         .DepthOrArraySize = 6,
                         .MipLevels = 1,
                         .Format = DXGI_FORMAT_R32_TYPELESS,
                         .SampleDesc = {.Count = 1, .Quality = 0},
                         .Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN,
                         .Flags = D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL},
        .viewFlags = TextureView_Srv | TextureView_Dsv,
        .optimizedClear = {ClearValue{
            .type = ClearValue::DepthStencil,
            .format = DXGI_FORMAT_D32_FLOAT,
            .depthStencil = {.depth = 1.0f, .stencil = 0}}},
        .cubeMap = true};
    gGraphicsDevice.CreateTexture(shadowMapDesc, nullptr, light.depthTex);

    static const auto lightProj =
        Math::Mat4::Projection(Math::DegsToRads(90.0f), 0.1f, 100.0f, 1.0f);

    const auto lightInd = static_cast<u32>(mLights.Size() - 1);
    for (u32 faceInd = 0; faceInd < 6; faceInd++)
    {
        const auto view = Math::Mat4::LookAt(Math::Point3{light.position},
                                             Math::Dir3{cubeDirs[faceInd]} +
                                                 Math::Point3{light.position},
                                             Math::Dir3{upDirs[faceInd]});
        const auto viewProj = view * lightProj;

        ShadowPass shadowPass{};
        shadowPass.type = PassType::Shadow;
        shadowPass.lightIndex = lightInd;
        shadowPass.faceIndex = faceInd;
        shadowPass.viewProj = viewProj;
        shadowPass.frustum = Math::Frustum::FromViewProj(viewProj);
        shadowPass.depthTex = gGraphicsDevice.CreateArrayDSV(
            light.depthTex, 0, faceInd, 1, DXGI_FORMAT_D32_FLOAT);
        mShadowPasses.Append(shadowPass);
    }
}

void RenderWorld::AddSpotLight(Float3 color, Float3 position, Float3 dir,
                               float innerTheta, float outerTheta)
{
    mLights.Append({});
    Light& light = mLights.Back();
    light.color = color;
    light.position = position;
    light.direction = dir;
    light.cosInner = Math::Cos(innerTheta);
    light.cosOuter = Math::Cos(outerTheta);
    light.type = LightType::Spot;

    const TextureDesc shadowMapDesc{
        .resourceDesc = {.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D,
                         .Alignment = 0,
                         .Width = 1024,
                         .Height = 1024,
                         .DepthOrArraySize = 1,
                         .MipLevels = 1,
                         .Format = DXGI_FORMAT_R32_TYPELESS,
                         .SampleDesc = {.Count = 1, .Quality = 0},
                         .Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN,
                         .Flags = D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL},
        .viewFlags = TextureView_Srv | TextureView_Dsv,
        .optimizedClear = {ClearValue{
            .type = ClearValue::DepthStencil,
            .format = DXGI_FORMAT_D32_FLOAT,
            .depthStencil = {.depth = 1.0f, .stencil = 0}}},
        .cubeMap = false};
    gGraphicsDevice.CreateTexture(shadowMapDesc, nullptr, light.depthTex);

    const auto proj =
        Math::Mat4::Projection(outerTheta * 2.0f, 0.1f, 100.0f, 1.0f);
    const auto view = Math::Mat4::LookAt(
        Math::Point3{position}, Math::Dir3{dir} + Math::Point3{light.position},
        Math::Dir3{0.0f, 1.0f, 0.0f});
    const auto viewProj = view * proj;

    light.matrix = viewProj;

    ShadowPass shadowPass{};
    shadowPass.type = PassType::Shadow;
    shadowPass.lightIndex = static_cast<u32>(mLights.Size() - 1);
    shadowPass.faceIndex = 0;
    shadowPass.frustum = Math::Frustum::FromViewProj(viewProj);
    shadowPass.depthTex = light.depthTex.dsvDescriptor;
    shadowPass.viewProj = light.matrix;
    mShadowPasses.Append(shadowPass);
}

void RenderWorld::Build()
{
    mTotalInstanceCount = 0;
    mMainPass.objects.Clear();
    mTransparentPass.objects.Clear();
    for (ShadowPass& shadowPass : mShadowPasses)
    {
        shadowPass.objects.Clear();
    }

    const auto mainFrustum =
        Math::Frustum::FromViewProj(mCamera.GetWorldToProj());

    for (RenderObjectIndex i = 0; i < mRenderObjects.Size(); i++)
    {
        const RenderObject& ro = mRenderObjects[i];

        const Math::AABB aabb = Math::TransformAABB(
            ro.submesh.mesh->submeshes[ro.submesh.submesh].aabb, ro.transform);

        if (Math::Intersects(mainFrustum, aabb))
        {
            const Math::Point3 center =
                (Math::Vec4{aabb.min} + Math::Vec4{aabb.max}) * 0.5f;
            const float depth = Math::DotScalar(center - mCamera.GetPos(),
                                                mCamera.GetBasis().z);

            if (ro.material->blendMode == BlendMode::Opaque)
                mMainPass.objects.Append({ro.submesh, ro.material, i, depth});
            else
                mTransparentPass.objects.Append(
                    {ro.submesh, ro.material, i, depth});
        }

        if ((ro.material->flags & Material::CastsShadow) &&
            ro.material->blendMode == BlendMode::Opaque)
        {
            for (ShadowPass& shadowPass : mShadowPasses)
            {
                if (Math::Intersects(shadowPass.frustum, aabb))
                {
                    shadowPass.objects.Append({ro.submesh, ro.material, i});
                }
            }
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
    InitPass(mTransparentPass);
    for (ShadowPass& shadowPass : mShadowPasses)
    {
        InitPass(shadowPass);
    }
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

void RenderWorld::SetRadianceCubemap(StringID name, float exposure)
{
    gAssetManager.Release(mRadianceCubemap);
    mRadianceCubemap = gAssetManager.LoadOrGet<Texture>(name);
    mEnvironmentExposure = exposure;
}

void RenderWorld::InitPass(MeshPass& pass)
{
    ASSERT(mTotalInstanceCount + pass.objects.Size() <= MaxInstances);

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
            u64 pipeline : 12;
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

        u64 sortKey = 0;
        const u32 depthBits = BitCast<u32>(Math::Max(obj.depth, 0.0f));

        if (pass.type == PassType::Transparent)
        {
            sortKey = static_cast<u32>(~depthBits);
        }
        else
        {
            const SortKey opaqueKey = {
                .bits = {
                    .depth = depthBits >> 17,
                    .submesh = obj.submesh.submesh,
                    .mesh = obj.submesh.mesh.index,
                    .material = obj.material.index,
                    .pipeline = gRenderer.GetPipeline(getPipelineKey(mat)),
                }};
            ASSERT(opaqueKey.bits.pipeline != 0);
        }

        ObjectSortKey objSort{};
        objSort.objectIndex = i;
        objSort.sortKey = sortKey;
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
    firstBatch.first = static_cast<u32>(mTotalInstanceCount);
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
            batch.first = i + static_cast<u32>(mTotalInstanceCount);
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

    auto* mappedInstances =
        reinterpret_cast<InstanceData*>(
            mInstanceBuffer[gGraphicsDevice.GetFrameIndex()].mapped) +
        mTotalInstanceCount;

    for (i = 0; i < pass.sortedObjects.Size(); i++)
    {
        const PassObject& obj = pass.objects[pass.sortedObjects[i].objectIndex];
        mappedInstances[i].objectIndex = obj.renderObject;
    }

    mTotalInstanceCount += pass.sortedObjects.Size();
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
