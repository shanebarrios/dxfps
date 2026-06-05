#include "Graphics/RenderWorld.h"
#include "Assets/AssetLib.h"
#include "Core/File.h"
#include "Core/Input.h"
#include "Core/Logger.h"
#include "Graphics/GraphicsDevice.h"
#include "Graphics/Renderer.h"
#include "Graphics/TextureHelpers.h"
#include "Graphics/DX12Utils.h"
#include "Lib/Timer.h"

namespace Graphics
{
static constexpr usize MaxCommands = 1000;
static constexpr usize MaxObjects = 1000;
static constexpr usize MaxMaterials = 1000;

void MeshPass::Init()
{
    instanceBuffer = gGraphicsDevice.CreateBuffer(
        {.size = sizeof(InstanceData) * MaxObjects,
         .stride = sizeof(InstanceData),
         .viewFlags = Graphics::BufferView_Srv,
         .access = Graphics::BufferAccess::GPUUpload});
}

void MeshPass::Shutdown()
{
    gGraphicsDevice.DestroyBuffer(instanceBuffer);
}

void RenderWorld::Init()
{
    auto [idx, material] = CreateMaterial("default");
    material.baseColorFactors = {0.5f, 0.5f, 0.5f, 1.0f};

    // Null mesh
    mMeshes.Append({});

    for (const auto& entry :
         gFileSystem.IterateDirRecursive(Assets::ExportPath))
    {
        const String& name = entry.GetPath();
        const StringID id = ToStringID(name);
        auto [it, inserted] = mInternedPaths.Insert(id, name);
        if (!inserted || id == 0)
            LOG_ERROR("String ID collision with %s -> %llx!", name.CStr(), id);
    }

    mObjectBuffer = gGraphicsDevice.CreateBuffer(
        {.size = sizeof(ObjectData) * MaxObjects,
         .stride = sizeof(ObjectData),
         .viewFlags = Graphics::BufferView_Srv,
         .access = Graphics::BufferAccess::GPUUpload});
    mMaterialBuffer = gGraphicsDevice.CreateBuffer(
        {.size = sizeof(ShaderMaterial) * MaxMaterials,
         .stride = sizeof(ShaderMaterial),
         .viewFlags = Graphics::BufferView_Srv,
         .access = Graphics::BufferAccess::GPUUpload});

    mMainPass.type = PassType::Main;
    mMainPass.Init();
    mShadowPass.type = PassType::Shadow;
    mShadowPass.Init();

    const auto dir = Math::Normalized({0.3f, -0.7f, -0.05f});
    // mLights.Append(Light{.type = LightType::Directional,
    //  .color = {1.0f, 1.0f, 1.0f},
    //  .direction = dir});
    mLights.Append(Light{.type = LightType::Point,
                         .color = {40.0f, 40.0f, 40.0f},
                         .position = {0.0f, 6.0f, 0.0f}});
}
void RenderWorld::Shutdown()
{
    mMainPass.Shutdown();
    mShadowPass.Shutdown();
    gGraphicsDevice.DestroyBuffer(mObjectBuffer);
    gGraphicsDevice.DestroyBuffer(mMaterialBuffer);
    for (auto [_, tex] : mTextureMap)
    {
        gGraphicsDevice.DestroyTexture(tex);
    }
    for (Mesh& mesh : mMeshes)
    {
        gRenderer.FreeMeshSuballocation(mesh.suballocation);
    }
}

void RenderWorld::Update(const Timer& timer)
{
    constexpr float sens = 0.05f;
    constexpr float speed = 5.0f;
    const float dYaw = -Input::GetDeltaMouseX() * sens;
    const float dPitch = -Input::GetDeltaMouseY() * sens;
    mCamera.Rotate(dYaw, dPitch);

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

    mLights[0].position = {0.0f, 5.0f + 4.0f * Math::Cos(timer.GetTotalTime()), 0.0f};
}

void RenderWorld::LoadPrefab(StringView name)
{
    File* file = gFileSystem.OpenFileRead(name);

    ArenaScope arena = gMemorySystem.GetScratch();

    Assets::PrefabHeader header;
    file->Read(&header, sizeof(header));
    ASSERT(header.magic == Assets::PrefabMagic &&
           header.version == Assets::PrefabVersion);
    const u32 n = header.nodeCount;

    auto* matrices = arena.AllocateArr<Matrix4<float>>(n);
    auto* parents = arena.AllocateArr<i32>(n);
    auto* strTableOffsets = arena.AllocateArr<i32>(n);
    auto* meshRefs = arena.AllocateArr<StringID>(n);

    file->Read(matrices, sizeof(matrices[0]) * n);
    file->Read(parents, sizeof(parents[0]) * n);
    file->Read(strTableOffsets, sizeof(strTableOffsets[0]) * n);
    file->Read(meshRefs, sizeof(meshRefs[0]) * n);
    gFileSystem.Close(file);

    DynArray<Object> objects{};

    DynArray<bool> finalized(n, false);

    u32 resolved = 0;
    while (resolved < n)
    {
        for (u32 i = 0; i < n; i++)
        {
            if (finalized[i])
                continue;
            if (parents[i] == -1)
            {
                resolved++;
                finalized[i] = true;
            }
            else if (finalized[parents[i]])
            {
                const Math::Mat4 localTransform = Math::Mat4(matrices[i].data);
                const Math::Mat4 parentTransform =
                    Math::Mat4(matrices[parents[i]].data);
                const Math::Mat4 worldTransform =
                    localTransform * parentTransform;
                Math::Mat4Cpy(worldTransform, matrices[i].data);
                resolved++;
                finalized[i] = true;
            }
        }
    }

    for (u32 i = 0; i < n; i++)
    {
        if (meshRefs[i] != 0)
        {
            Object object{};
            object.mesh = LoadMesh(meshRefs[i]);
            object.transform = Math::Mat4{matrices[i].data};
            objects.Append(object);
        }
    }

    mObjects = Move(objects);
}

MeshIndex RenderWorld::LoadMesh(StringID pathId)
{
    if (auto it = mMeshMap.Find(pathId); it != mMeshMap.end())
    {
        return it->second;
    }

    auto pathNameIt = mInternedPaths.Find(pathId);
    if (pathNameIt == mInternedPaths.end())
    {
        LOG_ERROR("Unkown StringID %llu", pathId);
        return 0;
    }

    const String& path = pathNameIt->second;
    File* file = gFileSystem.OpenFileRead(Assets::GetPath(path));

    Assets::MeshHeader header;
    file->Read(&header, sizeof(header));
    ASSERT(header.magic == Assets::MeshMagic &&
           header.version == Assets::MeshVersion);
    ASSERT(header.positionFormat == VertexPos32::Format &&
           header.normalFormat == VertexNorm32::Format &&
           header.tangentFormat == VertexTan32::Format &&
           header.uvFormat == VertexUV32::Format &&
           header.indexFormat == DXGI_FORMAT_R32_UINT);

    MeshIndex meshIdx = static_cast<MeshIndex>(mMeshes.Size());

    Mesh mesh{};

    ArenaScope arena = gMemorySystem.GetScratch();
    auto* submeshRecords =
        arena.AllocateArr<Assets::SubmeshRecord>(header.submeshCount);
    file->Read(submeshRecords,
               header.submeshCount * sizeof(Assets::SubmeshRecord));
    mesh.submeshes.Reserve(header.submeshCount);
    for (u32 i = 0; i < header.submeshCount; i++)
    {
        const auto& record = submeshRecords[i];
        mesh.submeshes.Append(
            Submesh{.indexBegin = record.indexBegin,
                    .indexCount = record.indexCount,
                    .material = LoadMaterial(record.materialPath)});
    }

    const usize posSize = header.vertexCount * sizeof(VertexPos32);
    const usize normSize = header.vertexCount * sizeof(VertexNorm32);
    const usize tanSize = header.vertexCount * sizeof(VertexTan32);
    const usize uvSize = header.vertexCount * sizeof(VertexUV32);
    const usize indexSize = header.indexCount * sizeof(u32);
    const usize totalSize = posSize + normSize + tanSize + uvSize + indexSize;

    mesh.suballocation = gRenderer.SuballocateMesh(totalSize);

    UploadBuffer& uploadBuf = gGraphicsDevice.GetUploadBuffer();
    UploadContext uploadCtx = uploadBuf.ResourceUploadBegin(totalSize, 4);

    Graphics::GPUBuffer* megabuffer = gRenderer.GetMegaMeshBuffer();

    usize relOffset = 0;
    usize globalOffset = mesh.suballocation.offset;
    usize fileOffset = 0;

    auto readAndCreateView = [&](usize size, BufferView& outView,
                                 DXGI_FORMAT format) {
        const usize elementSize = DX12::Utils::GetSizeForFormat(format);
        const usize base = mesh.suballocation.offset;
        const usize globalOffset =
            (base + relOffset + elementSize - 1) / elementSize * elementSize;
        relOffset = globalOffset - base;
        file->Read(uploadCtx.mapped + relOffset, size);
        outView = {
            gGraphicsDevice.CreateSRV(megabuffer, globalOffset, size, format),
            globalOffset, size};
        relOffset += size;
        fileOffset += size;
    };

    readAndCreateView(posSize, mesh.posView, VertexPos32::Format);
    readAndCreateView(normSize, mesh.normalView, VertexNorm32::Format);
    readAndCreateView(tanSize, mesh.tangentView, VertexTan32::Format);
    readAndCreateView(uvSize, mesh.uvView, VertexUV32::Format);

    file->Read(uploadCtx.mapped + fileOffset, indexSize);
    mesh.indexView = {.descriptor = {},
                      .offset = fileOffset + mesh.suballocation.offset,
                      .size = indexSize};

    uploadCtx.cmdList->CopyBufferRegion(
        megabuffer->resource, mesh.suballocation.offset, uploadCtx.buffer,
        uploadCtx.bufferOffset, totalSize);

    uploadBuf.ResourceUploadSubmit(uploadCtx);
    gFileSystem.Close(file);

    mMeshes.Append(Move(mesh));
    mMeshMap.Insert(pathId, meshIdx);
    LOG_INFO("Loaded mesh %llx -> %s", pathId, path.CStr());
    return meshIdx;
}

MaterialIndex RenderWorld::LoadMaterial(StringID pathId)
{
    if (pathId == StringID{})
        return 0;

    if (auto it = mMaterialMap.Find(pathId); it != mMaterialMap.end())
    {
        return it->second;
    }

    auto pathNameIt = mInternedPaths.Find(pathId);
    if (pathNameIt == mInternedPaths.end())
    {
        LOG_ERROR("Unkown StringID %llu", pathId);
        return 0;
    }

    File* file = gFileSystem.OpenFileRead(Assets::GetPath(pathNameIt->second));

    Assets::MatHeader header;
    file->Read(&header, sizeof(header));

    auto [matIdx, mat] = CreateMaterial(pathId);
    mat.baseColorFactors = header.baseColorFactor;
    mat.baseColorTex =
        LoadTexture(header.textures[Assets::TextureSlot::BaseColor]);
    mat.occRoughMetalNormalFactors.x = header.occlusionStrength;
    mat.occRoughMetalNormalFactors.y = header.roughnessFactor;
    mat.occRoughMetalNormalFactors.z = header.metallicFactor;
    mat.occRoughMetalNormalFactors.w = header.normalScale;
    mat.occRoughMetalTex =
        LoadTexture(header.textures[Assets::TextureSlot::MetallicRoughness]);
    mat.normalTex = LoadTexture(header.textures[Assets::TextureSlot::Normal]);
    mat.blendMode = header.blendMode;
    mat.alphaCompare = header.alphaCutoff;
    mat.flags = header.flags;
    if (mat.blendMode == BlendMode::Opaque)
        mat.flags |= Material::CastsShadow;
    LOG_INFO("Loaded material %llx -> %s", pathId, pathNameIt->second.CStr());

    return matIdx;
}

Graphics::Texture* RenderWorld::LoadTexture(StringID pathId)
{
    if (pathId == StringID{})
        return nullptr;
    if (auto it = mTextureMap.Find(pathId); it != mTextureMap.end())
        return it->second;
    auto pathNameIt = mInternedPaths.Find(pathId);
    if (pathNameIt == mInternedPaths.end())
    {
        LOG_ERROR("Unknown StringID %llu", pathId);
        return nullptr;
    }
    Graphics::Texture* tex = Graphics::LoadTextureFromDDS(
        Assets::GetPath(pathNameIt->second).CStr());
    mTextureMap.Insert(pathId, tex);
    LOG_INFO("Loaded texture %llx -> %s", pathId, pathNameIt->second.CStr());

    return tex;
}

Pair<MaterialIndex, Material&> RenderWorld::CreateMaterial(StringID name)
{
    if (auto it = mMaterialMap.Find(name); it != mMaterialMap.end())
        return {it->second, mMaterials[static_cast<usize>(it->second)]};
    mMaterialMap.Insert(name, static_cast<MaterialIndex>(mMaterials.Size()));

    const MaterialIndex idx = static_cast<MaterialIndex>(mMaterials.Size());
    mMaterials.Append({});
    Material& mat = mMaterials.Back();
    return {idx, mat};
}

// NOTE: This would break if called more than once. Fix this
void RenderWorld::Build()
{
    for (const Object& object : mObjects)
    {
        const Mesh& mesh = mMeshes[object.mesh];
        for (u32 submeshIndex = 0; submeshIndex < mesh.submeshes.Size();
             submeshIndex++)
        {
            const Submesh& submesh = mesh.submeshes[submeshIndex];
            RenderObject ro{};
            ro.submesh = {object.mesh, submeshIndex};
            ro.material = submesh.material;
            ro.transform = object.transform;

            const RenderObjectIndex roIdx =
                static_cast<RenderObjectIndex>(mRenderObjects.Size());
            mRenderObjects.Append(ro);

            const Material& mat = mMaterials[ro.material];
            mMainPass.objects.Append({ro.submesh, ro.material, roIdx});
            if (mat.flags & Material::CastsShadow)
                mShadowPass.objects.Append({ro.submesh, ro.material, roIdx});
        }
    }

    ObjectData* mappedObjects =
        reinterpret_cast<ObjectData*>(mObjectBuffer->mapped);
    for (usize i = 0; i < mRenderObjects.Size(); i++)
    {
        mappedObjects[i].transform = mRenderObjects[i].transform;
        mappedObjects[i].vertexBufferIndices =
            mMeshes[mRenderObjects[i].submesh.mesh].GetDescriptorIndices();
    }

    ShaderMaterial* mappedMaterials =
        reinterpret_cast<ShaderMaterial*>(mMaterialBuffer->mapped);
    for (usize i = 0; i < mMaterials.Size(); i++)
    {
        Material& mat = mMaterials[i];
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
        mat.ClearDirty();
    }

    InitPass(mMainPass);
    InitPass(mShadowPass);
}

void RenderWorld::InitPass(MeshPass& pass)
{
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

    for (const PassObject& obj : pass.objects)
    {

        const Material& mat = mMaterials[obj.material];

        const SortKey sortKey = {
            .bits = {
                .depth = 0,
                .submesh = obj.submesh.submesh,
                .mesh = obj.submesh.mesh,
                .material = static_cast<u64>(obj.material),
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

    const PassObject& firstObj =
        pass.objects[pass.sortedObjects.Front().objectIndex];

    Batch firstBatch{};
    firstBatch.pipeline = getPipelineKey(mMaterials[firstObj.material]);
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
        const MaterialIndex prevMaterial = pass.indirectBatches.Back().material;
        if (obj.submesh == prevMesh && obj.material == prevMaterial)
        {
            pass.indirectBatches.Back().count++;
        }
        else
        {
            Batch batch{};
            batch.pipeline = getPipelineKey(mMaterials[obj.material]);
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

    auto* mappedInstances =
        reinterpret_cast<InstanceData*>(pass.instanceBuffer->mapped);

    for (i = 0; i < pass.sortedObjects.Size(); i++)
    {
        const PassObject& obj = pass.objects[pass.sortedObjects[i].objectIndex];
        mappedInstances[i].objectIndex = obj.renderObject;
    }
}
} // namespace Graphics
