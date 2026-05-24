#include "Graphics/RenderWorld.h"
#include "Assets/AssetLib.h"
#include "Core/File.h"
#include "Core/Input.h"
#include "Core/Logger.h"
#include "Graphics/Renderer.h"
#include "Graphics/GraphicsDevice.h"
#include "Graphics/TextureHelpers.h"
#include "Lib/Timer.h"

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

    mMainPass.Init();

    const auto dir = Math::Normalized({0.0f, -1.0f, 0.0f});
    mLights.Append(Light{.type = LightType::Directional,
                         .specular = {1.0f, 1.0f, 1.0f},
                         .diffuse = {1.0f, 1.0f, 1.0f},
                         .direction = dir});
}

void RenderWorld::Shutdown()
{
    mMainPass.Shutdown();
    gGraphicsDevice.DestroyBuffer(mMegaVertexBuffer);
    gGraphicsDevice.DestroyBuffer(mMegaIndexBuffer);
    gGraphicsDevice.DestroyBuffer(mObjectBuffer);
    gGraphicsDevice.DestroyBuffer(mMaterialBuffer);
    for (auto [_, tex] : mTextureMap)
    {
        gGraphicsDevice.DestroyTexture(tex);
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

    ArenaScope arena = gMemorySystem.GetScratch();

    auto* vertexBuffer = arena.AllocateArr<u8>(header.vertexBufferSize);
    auto* indexBuffer = arena.AllocateArr<u8>(header.indexBufferSize);
    auto* submeshes =
        arena.AllocateArr<Assets::SubmeshRecord>(header.submeshCount);
    file->Read(submeshes, sizeof(submeshes[0]) * header.submeshCount);
    file->Read(vertexBuffer, header.vertexBufferSize);
    file->Read(indexBuffer, header.indexBufferSize);
    gFileSystem.Close(file);

    MeshIndex meshIdx = static_cast<MeshIndex>(mMeshes.Size());

    Mesh mesh{};

    mesh.submeshes.Reserve(header.submeshCount);

    for (const auto& submesh :
         Span<Assets::SubmeshRecord>{submeshes, header.submeshCount})
    {
        mesh.submeshes.Append({.indexBegin = submesh.indexBegin,
                               .indexCount = submesh.indexCount,
                               .material = LoadMaterial(submesh.materialPath)});
    }

    ASSERT(header.vertexFormat == Assets::VertexFormat::PosNormUV32F &&
           header.indexSize == 4);
    ASSERT(header.vertexBufferSize % sizeof(Assets::VertexPosNormUV32F) == 0 &&
           header.indexBufferSize % 4 == 0);

    DynArray<Vertex> vertices(header.vertexBufferSize /
                              sizeof(Assets::VertexPosNormUV32F));
    DynArray<u32> indices(header.indexBufferSize / sizeof(u32));

    const auto* unpackedVertices =
        reinterpret_cast<const Assets::VertexPosNormUV32F*>(vertexBuffer);
    const auto* unpackedIndices = reinterpret_cast<const u32*>(indexBuffer);

    for (u32 i = 0; i < static_cast<u32>(vertices.Size()); i++)
    {
        vertices[i].pos = unpackedVertices[i].position;
        vertices[i].normal = unpackedVertices[i].normal;
        vertices[i].uvX = unpackedVertices[i].uv.x;
        vertices[i].uvY = unpackedVertices[i].uv.y;
    }
    for (u32 i = 0; i < static_cast<u32>(indices.Size()); i++)
    {
        indices[i] = unpackedIndices[i];
    }

    mesh.vertices = Move(vertices);
    mesh.indices = Move(indices);

    mMeshes.Append(Move(mesh));
    LOG_INFO("Loaded mesh %llx -> %s", pathId, path.CStr());
    mMeshMap.Insert(pathId, meshIdx);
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

    MaterialIndex idx = static_cast<MaterialIndex>(mMaterials.Size());

    auto [matIdx, mat] = CreateMaterial(pathId);
    mat.baseColorFactors = header.baseColorFactor;
    mat.baseColorTex =
        LoadTexture(header.textures[Assets::TextureSlot::BaseColor]);
    mat.metalRoughFactors.x = header.metallicFactor;
    mat.metalRoughFactors.y = header.roughnessFactor;
    mat.metalRoughTex =
        LoadTexture(header.textures[Assets::TextureSlot::MetallicRoughness]);
    mat.blendMode = header.blendMode;
    mat.alphaCompare = header.alphaCutoff;
    mat.flags = header.flags;
    LOG_INFO("Loaded material %llx -> %s", pathId, pathNameIt->second.CStr());

    return idx;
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
    MergeMeshes();
    for (const Object& object : mObjects)
    {
        const MeshViewIndex beginMeshViewIdx = mMegaMeshViewMap[object.mesh];
        const Mesh& mesh = mMeshes[object.mesh];
        for (u32 submeshIndex = 0; submeshIndex < mesh.submeshes.Size();
             submeshIndex++)
        {
            const Submesh& submesh = mesh.submeshes[submeshIndex];
            RenderObject ro{};
            ro.mesh = beginMeshViewIdx + submeshIndex;
            ro.material = submesh.material;
            ro.transform = object.transform;

            const RenderObjectIndex roIdx =
                static_cast<RenderObjectIndex>(mRenderObjects.Size());
            mRenderObjects.Append(ro);

            // const Material& mat = mMaterials[ro.material];
            mMainPass.objects.Append({ro.mesh, ro.material, roIdx});
        }
    }

    ObjectData* mappedObjects =
        reinterpret_cast<ObjectData*>(mObjectBuffer->mapped);
    for (usize i = 0; i < mRenderObjects.Size(); i++)
    {
        mappedObjects[i].transform = mRenderObjects[i].transform;
    }

    ShaderMaterial* mappedMaterials =
        reinterpret_cast<ShaderMaterial*>(mMaterialBuffer->mapped);
    for (usize i = 0; i < mMaterials.Size(); i++)
    {
        Material& mat = mMaterials[i];
        ShaderMaterial& shaderMat = mappedMaterials[i];
        shaderMat.baseColorFactors = mat.baseColorFactors;
        shaderMat.metalRoughFactors = mat.metalRoughFactors;
        shaderMat.baseColorTex = mat.baseColorTex
                                     ? mat.baseColorTex->GetSRVIndex()
                                     : INVALID_TEX_INDEX;
        shaderMat.metalRoughTex = mat.metalRoughTex
                                      ? mat.metalRoughTex->GetSRVIndex()
                                      : INVALID_TEX_INDEX;
        shaderMat.uvScale = mat.uvScale;
        shaderMat.uvTranslate = mat.uvTranslate;
        shaderMat.alphaCompare = mat.alphaCompare;
        mat.ClearDirty();
    }

    InitPass(mMainPass);
}

void RenderWorld::MergeMeshes()
{
    Graphics::UploadBuffer& uploadBuf = gGraphicsDevice.GetUploadBuffer();

    const usize vertexCount =
        Accumulate(mMeshes.begin(), mMeshes.end(), 0,
                   [](const Mesh& m) { return m.vertices.Size(); });
    const usize indexCount =
        Accumulate(mMeshes.begin(), mMeshes.end(), 0,
                   [](const Mesh& m) { return m.indices.Size(); });
    const usize vertexByteCount = vertexCount * sizeof(Vertex);
    const usize indexByteCount = indexCount * sizeof(u32);

    Graphics::UploadContext uploadCtx =
        uploadBuf.ResourceUploadBegin(vertexByteCount + indexByteCount, 0);

    Vertex* mappedVertices = reinterpret_cast<Vertex*>(uploadCtx.mapped);

    u32* mappedIndices =
        reinterpret_cast<u32*>(uploadCtx.mapped + vertexByteCount);

    u32 vertexOffset = 0;
    u32 indexOffset = 0;
    MeshIndex meshIndex = 0;
    for (const Mesh& m : mMeshes)
    {
        const u32 meshVertexSize = static_cast<u32>(m.vertices.Size());
        const u32 meshIndexSize = static_cast<u32>(m.indices.Size());
        memcpy(mappedVertices + vertexOffset, m.vertices.Data(),
               meshVertexSize * sizeof(Vertex));
        memcpy(mappedIndices + indexOffset, m.indices.Data(),
               meshIndexSize * sizeof(u32));

        const MeshViewIndex viewBeginIdx =
            static_cast<MeshViewIndex>(mMegaMeshViews.Size());
        mMegaMeshViewMap.Insert(meshIndex, viewBeginIdx);
        for (const Submesh& submesh : m.submeshes)
        {
            MeshView meshView{};
            meshView.firstIndex = indexOffset + submesh.indexBegin;
            meshView.firstVertex = vertexOffset;
            meshView.indexCount = submesh.indexCount;
            mMegaMeshViews.Append(meshView);
        }
        vertexOffset += meshVertexSize;
        indexOffset += meshIndexSize;
        meshIndex++;
    }

    mMegaVertexBuffer = gGraphicsDevice.CreateBuffer(
        {.size = vertexByteCount,
         .stride = sizeof(Vertex),
         .viewFlags = Graphics::BufferView_Srv,
         .access = Graphics::BufferAccess::GPULocal});
    mMegaIndexBuffer = gGraphicsDevice.CreateBuffer(
        {.size = indexByteCount,
         .stride = sizeof(u32),
         .viewFlags = Graphics::BufferView_None,
         .access = Graphics::BufferAccess::GPULocal});

    uploadCtx.cmdList->CopyBufferRegion(
        mMegaVertexBuffer->resource, 0, uploadCtx.buffer,
        uploadCtx.bufferOffset, vertexByteCount);
    uploadCtx.cmdList->CopyBufferRegion(
        mMegaIndexBuffer->resource, 0, uploadCtx.buffer,
        uploadCtx.bufferOffset + vertexByteCount, indexByteCount);
    uploadBuf.ResourceUploadSubmit(uploadCtx);
}

void RenderWorld::InitPass(MeshPass& pass)
{
    union SortKey {
        struct
        {
            u16 mesh : 16;
            u16 material : 16;
            u16 pipeline : 16;
            u16 depth : 15;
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
                .mesh = static_cast<u16>(obj.mesh),
                .material = static_cast<u16>(obj.material),
                .pipeline = gRenderer.GetPipeline(getPipelineKey(mat)),
                .depth = 0,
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

    IndirectBatch firstBatch{};
    firstBatch.pipeline = getPipelineKey(mMaterials[firstObj.material]);
    firstBatch.first = 0;
    firstBatch.count = 0;
    firstBatch.mesh = firstObj.mesh;
    firstBatch.material = firstObj.material;
    pass.indirectBatches.Append(firstBatch);

    i = 0;
    for (const ObjectSortKey& objSort : pass.sortedObjects)
    {
        const PassObject& obj = pass.objects[objSort.objectIndex];
        const MeshIndex prevMesh = pass.indirectBatches.Back().mesh;
        const MaterialIndex prevMaterial = pass.indirectBatches.Back().material;
        if (obj.mesh == prevMesh && obj.material == prevMaterial)
        {
            pass.indirectBatches.Back().count++;
        }
        else
        {
            IndirectBatch batch{};
            batch.pipeline = getPipelineKey(mMaterials[obj.material]);
            batch.first = i;
            batch.count = 1;
            batch.mesh = obj.mesh;
            batch.material = obj.material;
            pass.indirectBatches.Append(batch);
        }
        i++;
    }

    pass.multibatches.Append({.first = 0, .count = 0});

    i = 0;
    for (const IndirectBatch& batch : pass.indirectBatches)
    {
        const IndirectBatch& cmpBatch =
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
