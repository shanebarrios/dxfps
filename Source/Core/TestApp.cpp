#include "Core/TestApp.h"
#include "Assets/AssetLib.h"
#include "Core/Engine.h"
#include "Core/File.h"
#include "Core/Input.h"
#include "Core/Logger.h"
#include "Graphics/GraphicsDevice.h"
#include "Graphics/GraphicsHelpers.h"
#include "Graphics/TextureHelpers.h"
#include "Lib/Timer.h"

using namespace Graphics;

static constexpr usize MaxMaterials = 256;

void TestApp::Init()
{
    gGraphicsDevice.Init();

    InitPipelines();

    for (GPUBuffer*& buf : mFrameConstantBuffers)
    {
        buf = gGraphicsDevice.CreateBuffer({.size = TempBufferSize,
                                            .stride = 0,
                                            .viewFlags = BufferView_None,
                                            .access = BufferAccess::GPUUpload});
    }

    const TextureDesc depthDesc{
        .resourceDesc = {.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D,
                         .Alignment = 0,
                         .Width = gGraphicsDevice.GetDisplayWidth(),
                         .Height = gGraphicsDevice.GetDisplayHeight(),
                         .DepthOrArraySize = 1,
                         .MipLevels = 1,
                         .Format = DXGI_FORMAT_D24_UNORM_S8_UINT,
                         .SampleDesc = {.Count = 4, .Quality = 0},
                         .Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN,
                         .Flags = D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL},
        .viewFlags = TextureView_Dsv,
        .optimizedClear = {
            ClearValue{.type = ClearValue::DepthStencil,
                       .depthStencil = {.depth = 1.0f, .stencil = 0}}}};
    mDepthBuffer = gGraphicsDevice.CreateTexture(depthDesc, nullptr);

    const TextureDesc backMSAADesc{
        .resourceDesc = {.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D,
                         .Alignment = 0,
                         .Width = gGraphicsDevice.GetDisplayWidth(),
                         .Height = gGraphicsDevice.GetDisplayHeight(),
                         .DepthOrArraySize = 1,
                         .MipLevels = 1,
                         .Format = DX12::BackBufferFormat,
                         .SampleDesc = {.Count = 4, .Quality = 0},
                         .Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN,
                         .Flags = D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET},
        .viewFlags = TextureView_Rtv,
        .optimizedClear = {
            ClearValue{.type = ClearValue::Color,
                       .color = {.value = {0.05f, 0.05f, 0.05f, 1.0f}}}}};
    mMSAARenderTex = gGraphicsDevice.CreateTexture(backMSAADesc, nullptr);

    const TextureDesc tmpDesc{
        .resourceDesc = {.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D,
                         .Alignment = 0,
                         .Width = gGraphicsDevice.GetDisplayWidth(),
                         .Height = gGraphicsDevice.GetDisplayHeight(),
                         .DepthOrArraySize = 1,
                         .MipLevels = 1,
                         .Format = DX12::BackBufferFormat,
                         .SampleDesc = {.Count = 1, .Quality = 0},
                         .Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN,
                         .Flags = D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS},
        .viewFlags =
            static_cast<TextureViewFlags>(TextureView_Uav | TextureView_Srv),
        .optimizedClear = {}};

    mScratchTex0 = gGraphicsDevice.CreateTexture(tmpDesc, nullptr);
    mScratchTex1 = gGraphicsDevice.CreateTexture(tmpDesc, nullptr);

    const BufferDesc materialDesc{.size = sizeof(ShaderMaterial) * MaxMaterials,
                                  .stride = sizeof(ShaderMaterial),
                                  .viewFlags = BufferView_Srv,
                                  .access = BufferAccess::Upload};

    mMaterialBuffer = gGraphicsDevice.CreateBuffer(materialDesc);
    mGraphicsContext = gGraphicsDevice.CreateGraphicsContext();
    mComputeContext = gGraphicsDevice.CreateComputeContext();

    InitScene();
}

void TestApp::Shutdown()
{
    gGraphicsDevice.WaitIdle();

    for (auto [_, pipeline] : mPipelines)
    {
        gGraphicsDevice.DestroyPipeline(pipeline);
    }

    for (GPUBuffer* buf : mFrameConstantBuffers)
    {
        gGraphicsDevice.DestroyBuffer(buf);
    }

    gGraphicsDevice.DestroyContext(mGraphicsContext);
    gGraphicsDevice.DestroyContext(mComputeContext);
    gGraphicsDevice.DestroyTexture(mDepthBuffer);
    gGraphicsDevice.DestroyBuffer(mMaterialBuffer);

    for (auto [_, tex] : mTextures)
    {
        gGraphicsDevice.DestroyTexture(tex);
    }
    for (auto [_, mesh] : mMeshes)
    {
        gGraphicsDevice.DestroyBuffer(mesh->buffers.vertex);
        gGraphicsDevice.DestroyBuffer(mesh->buffers.index);
        delete mesh;
    }

    gGraphicsDevice.DestroyTexture(mMSAARenderTex);
    gGraphicsDevice.DestroyTexture(mScratchTex0);
    gGraphicsDevice.DestroyTexture(mScratchTex1);

    gGraphicsDevice.Shutdown();
}

void TestApp::OnResize(int width, int height)
{
    gGraphicsDevice.ResizeDrawWindow(width, height);

    gGraphicsDevice.DestroyTexture(mDepthBuffer);
    gGraphicsDevice.DestroyTexture(mScratchTex0);
    gGraphicsDevice.DestroyTexture(mScratchTex1);
    gGraphicsDevice.DestroyTexture(mMSAARenderTex);

    const TextureDesc depthDesc{
        .resourceDesc = {.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D,
                         .Alignment = 0,
                         .Width = gGraphicsDevice.GetDisplayWidth(),
                         .Height = gGraphicsDevice.GetDisplayHeight(),
                         .DepthOrArraySize = 1,
                         .MipLevels = 1,
                         .Format = DXGI_FORMAT_D24_UNORM_S8_UINT,
                         .SampleDesc = {.Count = 4, .Quality = 0},
                         .Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN,
                         .Flags = D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL},
        .viewFlags = TextureView_Dsv,
        .optimizedClear = {
            ClearValue{.type = ClearValue::DepthStencil,
                       .depthStencil = {.depth = 1.0f, .stencil = 0}}}};
    mDepthBuffer = gGraphicsDevice.CreateTexture(depthDesc, nullptr);

    const TextureDesc backDescMSAA{
        .resourceDesc = {.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D,
                         .Alignment = 0,
                         .Width = gGraphicsDevice.GetDisplayWidth(),
                         .Height = gGraphicsDevice.GetDisplayHeight(),
                         .DepthOrArraySize = 1,
                         .MipLevels = 1,
                         .Format = DX12::BackBufferFormat,
                         .SampleDesc = {.Count = 4, .Quality = 0},
                         .Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN,
                         .Flags = D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET},
        .viewFlags = TextureView_Rtv,
        .optimizedClear = {
            ClearValue{.type = ClearValue::Color,
                       .color = {.value = {0.05f, 0.05f, 0.05f, 1.0f}}}}};

    const TextureDesc tmpDesc{
        .resourceDesc = {.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D,
                         .Alignment = 0,
                         .Width = gGraphicsDevice.GetDisplayWidth(),
                         .Height = gGraphicsDevice.GetDisplayHeight(),
                         .DepthOrArraySize = 1,
                         .MipLevels = 1,
                         .Format = DX12::BackBufferFormat,
                         .SampleDesc = {.Count = 1, .Quality = 0},
                         .Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN,
                         .Flags = D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS},
        .viewFlags =
            static_cast<TextureViewFlags>(TextureView_Uav | TextureView_Srv),
        .optimizedClear = {}};

    mMSAARenderTex = gGraphicsDevice.CreateTexture(backDescMSAA, nullptr);

    mScratchTex0 = gGraphicsDevice.CreateTexture(tmpDesc, nullptr);
    mScratchTex1 = gGraphicsDevice.CreateTexture(tmpDesc, nullptr);
}

void TestApp::InitScene()
{
    InternPaths();

    InitMaterials();
    InitGeometry();

    InitPrefabs();

    UploadMaterials();
    gGraphicsDevice.GetUploadBuffer().Flush();

    const auto dir = Math::Normalized({0.0f, -0.8f, 0.1f});

    mLights.Append(Light{.type = LightType::Directional,
                         .specular = {1.0f, 1.0f, 1.0f},
                         .diffuse = {1.0f, 1.0f, 1.0f},
                         .direction = dir});
}

void TestApp::InternPaths()
{
    for (const auto& entry :
         gFileSystem.IterateDirRecursive(Assets::ExportPath))
    {
        const String& name = entry.GetPath();
        const StringID id = ToStringID(name);
        auto [it, inserted] = mStringIdTable.Insert(id, name);
        if (!inserted || id == 0)
        {
            LOG_ERROR("String ID collision with %s -> %llx!", name.CStr(), id);
        }
    }
}

void TestApp::InitMaterials()
{
    Material& defaultMat = CreateMaterial("default");
    defaultMat.baseColorFactors = {0.5f, 0.5f, 0.5f, 1.0f};
}

void TestApp::InitPrefabs()
{
    File* file =
        gFileSystem.OpenFileRead(Assets::GetPath("Models/Sponza/Sponza.pfab"));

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

    DynArray<RenderObject> objects{};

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
            RenderObject object{};
            object.mesh = LoadMesh(meshRefs[i]);
            object.transform = Math::Mat4{matrices[i].data};
            objects.Append(object);
        }
    }

    mObjects = Move(objects);
}

Mesh* TestApp::LoadMesh(StringID pathId)
{
    if (auto it = mMeshes.Find(pathId); it != mMeshes.end())
    {
        return it->second;
    }

    auto pathNameIt = mStringIdTable.Find(pathId);
    if (pathNameIt == mStringIdTable.end())
    {
        LOG_ERROR("Unkown StringID %llu", pathId);
        return nullptr;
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

    Mesh* mesh = new Mesh{};

    mesh->submeshes.Reserve(header.submeshCount);

    for (const auto& submesh :
         Span<Assets::SubmeshRecord>{submeshes, header.submeshCount})
    {
        mesh->submeshes.Append(
            {.indexBegin = submesh.indexBegin,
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

    mesh->buffers = UploadMeshData(vertices, indices);
    LOG_INFO("Loaded mesh %llx -> %s", pathId, path.CStr());
    mMeshes.Insert(pathId, mesh);
    return mesh;
}

MaterialIndex TestApp::LoadMaterial(StringID pathId)
{
    if (pathId == StringID{})
        return 0;

    if (auto it = mMaterialMap.Find(pathId); it != mMaterialMap.end())
    {
        return it->second;
    }

    auto pathNameIt = mStringIdTable.Find(pathId);
    if (pathNameIt == mStringIdTable.end())
    {
        LOG_ERROR("Unkown StringID %llu", pathId);
        return 0;
    }

    File* file = gFileSystem.OpenFileRead(Assets::GetPath(pathNameIt->second));

    Assets::MatHeader header;
    file->Read(&header, sizeof(header));

    MaterialIndex idx = static_cast<MaterialIndex>(mMaterials.Size());

    Material& mat = CreateMaterial(pathId);
    mat.baseColorFactors = header.baseColorFactor;
    mat.baseColorTex =
        LoadTexture(header.textures[Assets::TextureSlot::BaseColor]);
    mat.metalRoughFactors.x = header.metallicFactor;
    mat.metalRoughFactors.y = header.roughnessFactor;
    mat.metalRoughTex =
        LoadTexture(header.textures[Assets::TextureSlot::MetallicRoughness]);
    mat.blendMode = header.alphaMode == Assets::AlphaMode::Opaque
                        ? BlendMode::Opaque
                        : BlendMode::Transparent;
    LOG_INFO("Loaded material %llx -> %s", pathId, pathNameIt->second.CStr());

    return idx;
}

Graphics::Texture* TestApp::LoadTexture(StringID pathId)
{
    if (pathId == StringID{})
        return nullptr;
    if (auto it = mTextures.Find(pathId); it != mTextures.end())
        return it->second;
    auto pathNameIt = mStringIdTable.Find(pathId);
    if (pathNameIt == mStringIdTable.end())
    {
        LOG_ERROR("Unknown StringID %llu", pathId);
        return nullptr;
    }
    Graphics::Texture* tex = Graphics::LoadTextureFromDDS(
        Assets::GetPath(pathNameIt->second).CStr());
    mTextures.Insert(pathId, tex);
    LOG_INFO("Loaded texture %llx -> %s", pathId, pathNameIt->second.CStr());

    return tex;
}

void TestApp::InitGeometry() {}

void TestApp::SubmitObjects()
{
    for (const RenderObject& object : mObjects)
    {
        for (const Submesh& submesh : object.mesh->submeshes)
        {
            Renderable r{};
            r.vertexBuffer = object.mesh->buffers.vertex;
            r.indexBuffer = object.mesh->buffers.index;
            r.transform = object.transform;
            r.material = submesh.material;
            r.indexBegin = submesh.indexBegin;
            r.indexCount = submesh.indexCount;

            const Material& mat = mMaterials[submesh.material];
            if (mat.blendMode == BlendMode::Opaque)
                mDrawQueue.opaque.Append(r);
            else if (mat.blendMode == BlendMode::Transparent)
                mDrawQueue.transparent.Append(r);
        }
    }
}

void TestApp::Update(const Timer& timer)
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

    const float theta =
        Math::Sin(timer.GetTotalTime() * 0.5f) * Math::Pi / 3.0f +
        Math::Pi / 2.0f;
    mLights[0].direction = {-Math::Cos(theta), -Math::Sin(theta), 0.0f};
}

void TestApp::Render()
{
    gGraphicsDevice.BeginFrame();
    mConstantBufferOffset = 0;
    mGraphicsContext->Reset();

    mGraphicsContext->InsertBarrier(mMSAARenderTex,
                                    D3D12_RESOURCE_STATE_RENDER_TARGET);
    mGraphicsContext->FlushBarriers();
    const Viewport viewport{
        .rect = {0.0f, 0.0f,
                 static_cast<float>(gGraphicsDevice.GetDisplayWidth()),
                 static_cast<float>(gGraphicsDevice.GetDisplayHeight())},
        .minDepth = 0.0f,
        .maxDepth = 1.0f};
    mGraphicsContext->SetViewports({&viewport, 1});

    const RectInt scissors{
        .x = 0,
        .y = 0,
        .width = static_cast<int>(gGraphicsDevice.GetDisplayWidth()),
        .height = static_cast<int>(gGraphicsDevice.GetDisplayHeight())};
    mGraphicsContext->SetScissorRects({&scissors, 1});

    mGraphicsContext->ClearRenderTarget(
        mMSAARenderTex, RGBA32F{.r = 0.05f, .g = 0.05f, .b = 0.05f, .a = 1.0f});
    mGraphicsContext->ClearDepthStencil(mDepthBuffer, 1.0f, 0);

    mGraphicsContext->SetRenderTargets({&mMSAARenderTex, 1}, mDepthBuffer);

    mGraphicsContext->SetPipeline(mPipelines["opaque"]);
    mGraphicsContext->SetTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    SubmitObjects();
    SetFrameConstants(mGraphicsContext);
    DrawRenderables(mGraphicsContext, mDrawQueue.opaque);

    mGraphicsContext->SetPipeline(mPipelines["transparent"]);
    DrawRenderables(mGraphicsContext, mDrawQueue.transparent);

    Graphics::Texture* backbuffer = gGraphicsDevice.GetBackbuffer();

    mGraphicsContext->InsertBarrier(mMSAARenderTex,
                                    D3D12_RESOURCE_STATE_RESOLVE_SOURCE);
    mGraphicsContext->InsertBarrier(backbuffer,
                                    D3D12_RESOURCE_STATE_RESOLVE_DEST);
    mGraphicsContext->FlushBarriers();
    mGraphicsContext->ResolveImage(mMSAARenderTex, backbuffer);

    mGraphicsContext->InsertBarrier(backbuffer, D3D12_RESOURCE_STATE_PRESENT);
    mGraphicsContext->FlushBarriers();
    gGraphicsDevice.SubmitContext(mGraphicsContext);
    gGraphicsDevice.EndFrame();
    gGraphicsDevice.Present();

    mDrawQueue.Reset();
}

Graphics::Texture* TestApp::GaussianBlur(Graphics::GraphicsContext* ctx,
                                         Graphics::Texture* in)
{
    ASSERT(in->HasSRV() && in->HasUAV());

    Graphics::Texture* scratch0 = in;
    Graphics::Texture* scratch1 =
        in == mScratchTex0 ? mScratchTex1 : mScratchTex0;
    ctx->InsertBarrier(scratch0,
                       D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE);
    ctx->InsertBarrier(scratch1, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    ctx->FlushBarriers();

    struct BlurConstants
    {
        u32 inTex;
        u32 outTex;
        u32 horizontal;
    };

    BlurConstants blurConstants{.inTex = scratch0->GetSRVIndex(),
                                .outTex = scratch1->GetUAVIndex(),
                                .horizontal = true};
    ctx->SetPipeline(mPipelines["gaussian_blur"]);
    ctx->SetPushConstants(blurConstants);
    ctx->Dispatch(Math::CeilingDiv(gGraphicsDevice.GetDisplayWidth(), 256),
                  gGraphicsDevice.GetDisplayHeight(), 1);
    ctx->InsertBarrier(scratch1,
                       D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE);
    ctx->InsertBarrier(scratch0, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    ctx->FlushBarriers();
    blurConstants.inTex = scratch1->GetSRVIndex();
    blurConstants.outTex = scratch0->GetUAVIndex();
    blurConstants.horizontal = false;
    ctx->SetPushConstants(blurConstants);
    ctx->Dispatch(Math::CeilingDiv(gGraphicsDevice.GetDisplayHeight(), 256),
                  gGraphicsDevice.GetDisplayWidth(), 1);
    return scratch0;
}

Graphics::Texture* TestApp::BilateralBlur(Graphics::GraphicsContext* ctx,
                                          Graphics::Texture* in)
{
    ASSERT(in->HasSRV());

    Graphics::Texture* out = mScratchTex0 == in ? mScratchTex1 : mScratchTex0;
    ctx->InsertBarrier(in, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE);
    ctx->InsertBarrier(out, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    ctx->FlushBarriers();

    struct BlurConstants
    {
        u32 inTex;
        u32 outTex;
        float sigmaD;
        float sigmaS;
    };

    const BlurConstants blurConstants{.inTex = in->GetSRVIndex(),
                                      .outTex = out->GetUAVIndex(),
                                      .sigmaD = 25.0f,
                                      .sigmaS = 0.8f};
    ctx->SetPipeline(mPipelines["bilateral_blur"]);
    ctx->SetPushConstants(blurConstants);
    ctx->Dispatch(Math::CeilingDiv(gGraphicsDevice.GetDisplayWidth(), 16),
                  Math::CeilingDiv(gGraphicsDevice.GetDisplayHeight(), 16), 1);
    return out;
}

Graphics::Texture* TestApp::SobelOperator(Graphics::GraphicsContext* ctx,
                                          Graphics::Texture* in)
{
    ASSERT(in->HasSRV());

    Graphics::Texture* out = mScratchTex0 == in ? mScratchTex1 : mScratchTex0;
    ctx->InsertBarrier(in, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE);
    ctx->InsertBarrier(out, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    ctx->FlushBarriers();

    struct SobelConstants
    {
        u32 inTex;
        u32 outTex;
    };

    const SobelConstants constants{.inTex = in->GetSRVIndex(),
                                   .outTex = out->GetUAVIndex()};
    ctx->SetPipeline(mPipelines["sobel"]);
    ctx->SetPushConstants(constants);
    ctx->Dispatch(Math::CeilingDiv(gGraphicsDevice.GetDisplayWidth(), 16),
                  Math::CeilingDiv(gGraphicsDevice.GetDisplayHeight(), 16), 1);
    return out;
}

void TestApp::DrawFullScreenQuad(Graphics::GraphicsContext* ctx,
                                 Graphics::Texture* tex)
{
    ASSERT(tex->HasSRV());

    ctx->InsertBarrier(tex, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
    ctx->FlushBarriers();

    ctx->SetPipeline(mPipelines["quad"_sid]);
    ctx->SetTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
    const u32 texInd = tex->GetSRVIndex();
    ctx->SetPushConstants(&texInd, 4, 0);
    ctx->DrawInstanced(4, 1, 0, 0);
}

void TestApp::DrawFullScreenQuadCombined(Graphics::GraphicsContext* ctx,
                                         Graphics::Texture* tex1,
                                         Graphics::Texture* tex2)
{
    ASSERT(tex1->HasSRV() && tex2->HasSRV());

    ctx->InsertBarrier(tex1, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
    ctx->InsertBarrier(tex2, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
    ctx->FlushBarriers();

    ctx->SetPipeline(mPipelines["combined"]);
    ctx->SetTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
    struct CombinedConstants
    {
        u32 tex1;
        u32 tex2;
    };
    const CombinedConstants constants{.tex1 = tex1->GetSRVIndex(),
                                      .tex2 = tex2->GetSRVIndex()};
    ctx->SetPushConstants(constants);
    ctx->DrawInstanced(4, 1, 0, 0);
}

void TestApp::UploadMaterials()
{
    ShaderMaterial* mappedMaterials =
        reinterpret_cast<ShaderMaterial*>(mMaterialBuffer->mapped);
    for (usize i = 0; i < mMaterials.Size(); i++)
    {
        Material& mat = mMaterials[i];
        if (mat.IsDirty())
        {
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
            mat.ClearDirty();
        }
    }
}

void TestApp::DrawRenderables(Graphics::GraphicsContext* ctx,
                              Span<const Renderable> renderables)
{
    for (const Renderable& renderable : renderables)
    {
        ctx->SetIndexBuffer(renderable.indexBuffer);
        const ObjectPushConstants objConstants{
            .transform = renderable.transform,
            .vertexBufferIndex = renderable.vertexBuffer->GetSRVIndex(),
            .materialIndex = static_cast<u32>(renderable.material)};
        ctx->SetPushConstants(objConstants);
        ctx->DrawIndexedInstanced(renderable.indexCount, 1,
                                  renderable.indexBegin, 0, 0);
        Engine::frameStats.drawCallCount++;
        Engine::frameStats.triangleCount += renderable.indexCount / 3;
    }
}

void TestApp::SetFrameConstants(Graphics::GraphicsContext* ctx)
{
    auto view = mCamera.GetWorldToView();
    const auto invView = Math::RTInverse(view);
    const auto proj = mCamera.GetViewToProj();
    const auto invProj = Math::InverseProjection(proj);
    const auto viewProj = view * proj;
    const Float3 cameraPos = mCamera.GetPos();

    FrameConstants constants{};
    constants.view = view;
    constants.invView = invView;
    constants.proj = proj;
    constants.invProj = invProj;
    constants.viewProj = viewProj;
    constants.invViewProj = Math::Mult(invProj, invView);
    constants.eyePos = {cameraPos.x, cameraPos.y, cameraPos.z, 1.0f};
    constants.renderTargetSize = {
        static_cast<float>(gGraphicsDevice.GetDisplayWidth()),
        static_cast<float>(gGraphicsDevice.GetDisplayHeight())};
    constants.invRenderTargetSize = {
        static_cast<float>(1.0f / gGraphicsDevice.GetDisplayWidth()),
        static_cast<float>(1.0f / gGraphicsDevice.GetDisplayHeight())};
    constants.nearPlane = mCamera.GetNearPlane();
    constants.farPlane = mCamera.GetFarPlane();
    constants.totalTime = 0;
    constants.deltaTime = 0;
    constants.ambientLight = mAmbientLight;
    constants.numLights = static_cast<i32>(mLights.Size());
    constants.materialBufferIndex = mMaterialBuffer->GetSRVIndex();

    memcpy(&constants.lights, mLights.Data(), mLights.Size() * sizeof(Light));

    memcpy(mFrameConstantBuffers[gGraphicsDevice.GetFrameIndex()]->mapped +
               mConstantBufferOffset,
           &constants, sizeof(FrameConstants));

    ctx->SetConstantBuffer(
        1, mFrameConstantBuffers[gGraphicsDevice.GetFrameIndex()],
        mConstantBufferOffset);
    mConstantBufferOffset += AlignUp<usize>(sizeof(constants), 256);
}

void TestApp::InitPipelines()
{
    const ArenaScope scope{gMemorySystem.GetScratch()};

    auto loadShader = [&](StringView name) -> Shader {
        auto path = String{"Shaders/"}.AppendPath(name).AppendExtension("cso");
        const FileData fileData =
            gFileSystem.ReadBinaryEntire(path, scope.GetArena());
        return {.code = fileData.mem, .codeSize = fileData.size};
    };

    HashTable<String, Shader> shaders{};

    for (const auto& entry : gFileSystem.IterateDir("Shaders"))
    {
        if (entry.GetPath().GetExtension() != "cso")
            continue;

        const String name = String{entry.GetPath()}.StripFileExtension();
        shaders.Insert(name, loadShader(name));
    }

    auto getShader = [&](StringView name) -> Shader {
        if (auto it = shaders.Find(name); it != shaders.end())
            return it->second;
        LOG_ERROR("Failed to load shader %s", name.Data());
        return {};
    };

    const GraphicsPipelineDesc desc{
        .vertexShader = getShader("BasicVS"),
        .hullShader = {},
        .domainShader = {},
        .geomShader = {},
        .pixelShader = getShader("BasicPS"),
        .rasterizerDesc = {.FillMode = D3D12_FILL_MODE_SOLID,
                           .CullMode = D3D12_CULL_MODE_NONE,
                           .FrontCounterClockwise = FALSE,
                           .DepthBias = 0,
                           .DepthBiasClamp = 0.0f,
                           .SlopeScaledDepthBias = 0.0f,
                           .DepthClipEnable = TRUE,
                           .MultisampleEnable = FALSE,
                           .AntialiasedLineEnable = FALSE,
                           .ForcedSampleCount = 0,
                           .ConservativeRaster =
                               D3D12_CONSERVATIVE_RASTERIZATION_MODE_OFF},
        .blendDesc = {.AlphaToCoverageEnable = FALSE,
                      .IndependentBlendEnable = FALSE,
                      .RenderTarget = {{.BlendEnable = FALSE,
                                        .LogicOpEnable = FALSE,
                                        .SrcBlend = D3D12_BLEND_ONE,
                                        .DestBlend = D3D12_BLEND_ZERO,
                                        .BlendOp = D3D12_BLEND_OP_ADD,
                                        .SrcBlendAlpha = D3D12_BLEND_ONE,
                                        .DestBlendAlpha = D3D12_BLEND_ZERO,
                                        .BlendOpAlpha = D3D12_BLEND_OP_ADD,
                                        .LogicOp = D3D12_LOGIC_OP_NOOP,
                                        .RenderTargetWriteMask =
                                            D3D12_COLOR_WRITE_ENABLE_ALL}}},
        .depthStencilDesc =
            {.DepthEnable = TRUE,
             .DepthWriteMask = D3D12_DEPTH_WRITE_MASK_ALL,
             .DepthFunc = D3D12_COMPARISON_FUNC_LESS,
             .StencilEnable = FALSE,
             .StencilReadMask = D3D12_DEFAULT_STENCIL_READ_MASK,
             .StencilWriteMask = D3D12_DEFAULT_STENCIL_WRITE_MASK,
             .FrontFace = {.StencilFailOp = D3D12_STENCIL_OP_KEEP,
                           .StencilDepthFailOp = D3D12_STENCIL_OP_KEEP,
                           .StencilPassOp = D3D12_STENCIL_OP_KEEP,
                           .StencilFunc = D3D12_COMPARISON_FUNC_ALWAYS},
             .BackFace = {.StencilFailOp = D3D12_STENCIL_OP_KEEP,
                          .StencilDepthFailOp = D3D12_STENCIL_OP_KEEP,
                          .StencilPassOp = D3D12_STENCIL_OP_KEEP,
                          .StencilFunc = D3D12_COMPARISON_FUNC_ALWAYS}},
        .renderTargetFormats = {DX12::BackBufferFormat},
        .numRenderTargets = 1,
        .sampleDesc = {.Count = 4, .Quality = 0},
        .topology = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE};

    mPipelines["opaque"_sid] = gGraphicsDevice.CreateGraphicsPipeline(desc);

    GraphicsPipelineDesc transparentDesc = desc;
    transparentDesc.blendDesc.RenderTarget[0] = {
        .BlendEnable = TRUE,
        .LogicOpEnable = FALSE,
        .SrcBlend = D3D12_BLEND_SRC_ALPHA,
        .DestBlend = D3D12_BLEND_INV_SRC_ALPHA,
        .BlendOp = D3D12_BLEND_OP_ADD,
        .SrcBlendAlpha = D3D12_BLEND_ONE,
        .DestBlendAlpha = D3D12_BLEND_INV_SRC_ALPHA,
        .BlendOpAlpha = D3D12_BLEND_OP_ADD,
        .LogicOp = D3D12_LOGIC_OP_NOOP,
        .RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_ALL};

    mPipelines["transparent"_sid] =
        gGraphicsDevice.CreateGraphicsPipeline(transparentDesc);

    GraphicsPipelineDesc billboardDesc = desc;
    billboardDesc.vertexShader = getShader("BillboardVS");
    billboardDesc.geomShader = getShader("BillboardGS");
    billboardDesc.pixelShader = getShader("BillboardPS");
    billboardDesc.topology = D3D12_PRIMITIVE_TOPOLOGY_TYPE_POINT;
    billboardDesc.rasterizerDesc.CullMode = D3D12_CULL_MODE_NONE;
    billboardDesc.blendDesc.AlphaToCoverageEnable = TRUE;

    mPipelines["billboard"_sid] =
        gGraphicsDevice.CreateGraphicsPipeline(billboardDesc);

    GraphicsPipelineDesc showNormalsDesc = desc;
    showNormalsDesc.vertexShader = getShader("DebugNormalsVS");
    showNormalsDesc.geomShader = getShader("DebugNormalsGS");
    showNormalsDesc.pixelShader = getShader("DebugNormalsPS");
    showNormalsDesc.topology = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;

    mPipelines["debug_normals"_sid] =
        gGraphicsDevice.CreateGraphicsPipeline(showNormalsDesc);

    mPipelines["gaussian_blur"_sid] = gGraphicsDevice.CreateComputePipeline(
        {.computeShader = getShader("GaussianBlurCS")});

    mPipelines["bilateral_blur"_sid] = gGraphicsDevice.CreateComputePipeline(
        {.computeShader = getShader("BilateralBlurCS")});

    GraphicsPipelineDesc quadDesc = desc;
    quadDesc.vertexShader = getShader("QuadVS");
    quadDesc.pixelShader = getShader("QuadPS");
    quadDesc.depthStencilDesc.DepthEnable = FALSE;
    quadDesc.sampleDesc.Count = 1;

    mPipelines["quad"_sid] = gGraphicsDevice.CreateGraphicsPipeline(quadDesc);

    GraphicsPipelineDesc combineDesc = quadDesc;
    combineDesc.pixelShader = getShader("CombineImagesPS");

    mPipelines["combined"] =
        gGraphicsDevice.CreateGraphicsPipeline(combineDesc);

    mPipelines["sobel"] = gGraphicsDevice.CreateComputePipeline(
        {.computeShader = getShader("SobelOperatorCS")});

    GraphicsPipelineDesc terrainDesc = desc;
    terrainDesc.vertexShader = getShader("PassthroughVS");
    terrainDesc.hullShader = getShader("TerrainHS");
    terrainDesc.domainShader = getShader("TerrainDS");
    terrainDesc.pixelShader = getShader("BasicPS");
    terrainDesc.topology = D3D12_PRIMITIVE_TOPOLOGY_TYPE_PATCH;

    mPipelines["terrain"] = gGraphicsDevice.CreateGraphicsPipeline(terrainDesc);

    GraphicsPipelineDesc bezierDesc = desc;
    bezierDesc.vertexShader = getShader("PassthroughVS");
    bezierDesc.hullShader = getShader("CubicBezierSurfaceHS");
    bezierDesc.domainShader = getShader("CubicBezierSurfaceDS");
    bezierDesc.pixelShader = getShader("BasicPS");
    bezierDesc.topology = D3D12_PRIMITIVE_TOPOLOGY_TYPE_PATCH;

    mPipelines["bezier"] = gGraphicsDevice.CreateGraphicsPipeline(bezierDesc);
}

Material& TestApp::CreateMaterial(StringID name)
{
    if (auto it = mMaterialMap.Find(name); it != mMaterialMap.end())
        return mMaterials[static_cast<usize>(it->second)];
    mMaterialMap.Insert(name, static_cast<MaterialIndex>(mMaterials.Size()));
    mMaterials.Append({});
    Material& mat = mMaterials.Back();
    return mat;
}
