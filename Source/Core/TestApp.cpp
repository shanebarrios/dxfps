#include "Core/TestApp.h"
#include "Core/File.h"
#include "Core/Input.h"
#include "Graphics/GeometryBuilder.h"
#include "Graphics/GraphicsDevice.h"
#include "Graphics/Texture.h"
#include "Lib/Timer.h"
#include "Tools/ObjLoader.h"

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
    gGraphicsDevice.DestroyBuffer(mBillboardVertices);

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
    InitMaterials();
    InitGeometry();

    UploadMaterials();
    gGraphicsDevice.GetUploadBuffer().Flush();

    const auto dir = Math::Normalized({0.0f, -0.8f, 0.1f});

    mLights.Append(Light{.type = LightType::Directional,
                         .specular = {1.0f, 1.0f, 1.0f},
                         .diffuse = {1.0f, 1.0f, 1.0f},
                         .direction = dir});
}

void TestApp::InitMaterials()
{
    mTextures["grass"_sid] = LoadTextureFromDDS("grass.dds");
    mTextures["water"_sid] = LoadTextureFromDDS("water1.dds");
    mTextures["tree1"_sid] = LoadTextureFromDDS("tree1.dds");
    mTextures["tree2"_sid] = LoadTextureFromDDS("tree2.dds");
    mTextures["tree3"_sid] = LoadTextureFromDDS("tree3.dds");

    Material& waterMat = CreateMaterial("water"_sid);
    waterMat.ambientMap = mTextures["water"_sid];
    waterMat.diffuseMap = mTextures["water"_sid];
    waterMat.specularMap = mTextures["water"_sid];
    waterMat.uvScale = {4.0f, 4.0f};
    waterMat.dissolve = 0.8f;
    waterMat.passType = PassType::Transparent;

    Material& mat = CreateMaterial("grass"_sid);
    mat.ambientMap = mTextures["grass"_sid];
    mat.diffuseMap = mTextures["grass"_sid];
    mat.specularMap = mTextures["grass"_sid];
    mat.uvScale = {8.0f, 8.0f};
}

void TestApp::InitGeometry()
{
    CPUGeometry hills = GeometryBuilder::BuildGrid(160.0f, 160.0f, 100, 100);

    auto heightFun = [](float x, float z) -> float {
        return .3f * z * Math::Sin(.1f * x) + .3f * x * Math::Cos(.1f * z);
    };

    auto partialX = [](float x, float z) -> float {
        return .03f * z * Math::Cos(.1f * x) + .3f * Math::Cos(.1f * z);
    };

    auto partialZ = [](float x, float z) -> float {
        return .3f * Math::Sin(.1f * x) - .03f * x * Math::Sin(.1f * z);
    };

    auto normalFunGen = [](auto&& partialX, auto&& partialZ) -> auto {
        return [&](float x, float z) -> Float3 {
            return Math::Normalized({-partialX(x, z), 1.f, -partialZ(x, z)});
        };
    };

    auto normalFun = normalFunGen(partialX, partialZ);

    for (auto& vertex : hills.vertices)
    {
        vertex.pos.y = heightFun(vertex.pos.x, vertex.pos.z);
        vertex.normal = normalFun(vertex.pos.x, vertex.pos.z);
    }

    const MeshBuffers hillsBuffers =
        UploadMeshData(hills.vertices, hills.indices);

    Mesh* hillsMesh = new Mesh{};
    hillsMesh->buffers = hillsBuffers;
    hillsMesh->submeshes.Append(Submesh{
        0, static_cast<u32>(hills.indices.Size()), mMaterialMap["grass"_sid]});
    mMeshes["hills"_sid] = hillsMesh;

    const CPUGeometry waterGeom =
        GeometryBuilder::BuildGrid(160.0f, 160.0f, 1, 1);
    const MeshBuffers waterBuffers =
        UploadMeshData(waterGeom.vertices, waterGeom.indices);

    Mesh* waterMesh = new Mesh{};
    waterMesh->buffers = waterBuffers;
    waterMesh->submeshes.Append(
        Submesh{0, static_cast<u32>(waterGeom.indices.Size()),
                mMaterialMap["water"_sid]});
    mMeshes["water"_sid] = waterMesh;

    DynArray<BillboardVertex> billboardVertices{};

    for (int i = 0; i < 100;)
    {
        const float x = Math::RandInRange(-80.0f, 80.0f);
        const float z = Math::RandInRange(-80.0f, 80.0f);

        const float y = heightFun(x, z) + 8.0f;
        if (y <= 8.0f)
            continue;

        Graphics::Texture* texs[] = {mTextures["tree1"_sid],
                                     mTextures["tree2"_sid],
                                     mTextures["tree3"_sid]};

        billboardVertices.Append({.pos = {x, y, z},
                                  .texIndex = texs[i % 3]->GetSRVIndex(),
                                  .size = {20.0f, 20.0f}});

        i++;
    }
    billboardVertices.Append({.pos = {0.0f, 5.0f, 0.0f},
                              .texIndex = mTextures["tree1"_sid]->GetSRVIndex(),
                              .size = {20.0f, 20.0f}});

    mBillboardVertices = gGraphicsDevice.CreateBuffer(
        {.size = sizeof(BillboardVertex) * billboardVertices.Size(),
         .stride = sizeof(BillboardVertex),
         .viewFlags = BufferView_Srv,
         .access = BufferAccess::GPULocal});

    const UploadContext ctx =
        gGraphicsDevice.GetUploadBuffer().ResourceUploadBegin(
            billboardVertices.Size() * sizeof(BillboardVertex), 0);
    memcpy(ctx.mapped, billboardVertices.Data(),
           billboardVertices.Size() * sizeof(BillboardVertex));
    ctx.cmdList->CopyBufferRegion(
        mBillboardVertices->resource, 0, ctx.buffer, ctx.bufferOffset,
        billboardVertices.Size() * sizeof(BillboardVertex));
    gGraphicsDevice.GetUploadBuffer().ResourceUploadSubmit(ctx);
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

    mControllerTransform =
        Math::Mat4::RotateAxis({1.0f, 1.0f, 1.0f}, timer.GetTotalTime()) *
        Math::Mat4::Translate(0.0f, 1.0f, -4.0f);

    Material& waterMat = mMaterials[mMaterialMap["water"_sid]];
    waterMat.uvTranslate.x += 0.1f * timer.GetDeltaTime();
    waterMat.uvTranslate.y += 0.02f * timer.GetDeltaTime();
    if (waterMat.uvTranslate.x > 1.0f)
        waterMat.uvTranslate.x -= 1.0f;
    if (waterMat.uvTranslate.y > 1.0f)
        waterMat.uvTranslate.y -= 1.0f;

    waterMat.dirty = true;

    UploadMaterials();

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

    Submit(mMeshes["hills"_sid]);
    Submit(mMeshes["water"_sid]);

    mGraphicsContext->SetPipeline(mPipelines["opaque"_sid]);
    SetFrameConstants();
    mGraphicsContext->SetTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    DrawRenderables(mGraphicsContext, mDrawQueue.opaqueObjects);

    mGraphicsContext->SetPipeline(mPipelines["billboard"_sid]);
    const DescriptorIndex billboardInd = mBillboardVertices->GetSRVIndex();
    mGraphicsContext->SetPushConstants(
        &billboardInd, 4, offsetof(ObjectPushConstants, vertexBufferIndex));
    mGraphicsContext->SetTopology(D3D_PRIMITIVE_TOPOLOGY_POINTLIST);
    mGraphicsContext->DrawInstanced(20, 1, 0, 0);

    mGraphicsContext->SetPipeline(mPipelines["transparent"_sid]);
    mGraphicsContext->SetTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    DrawRenderables(mGraphicsContext, mDrawQueue.transparentObjects);

    mGraphicsContext->InsertBarrier(mMSAARenderTex,
                                    D3D12_RESOURCE_STATE_RESOLVE_SOURCE);
    mGraphicsContext->InsertBarrier(mScratchTex0,
                                    D3D12_RESOURCE_STATE_RESOLVE_DEST);
    ;
    mGraphicsContext->FlushBarriers();
    mGraphicsContext->ResolveImage(mMSAARenderTex, mScratchTex0);

    // Graphics::Texture* res = GaussianBlur(mGraphicsContext, mScratchTex0);
    Graphics::Texture* sobel = SobelOperator(mGraphicsContext, mScratchTex0);
    Graphics::Texture* backbuffer = gGraphicsDevice.GetBackbuffer();
    mGraphicsContext->InsertBarrier(backbuffer,
                                    D3D12_RESOURCE_STATE_RENDER_TARGET);
    mGraphicsContext->FlushBarriers();
    mGraphicsContext->SetRenderTargets({&backbuffer, 1}, nullptr);

    DrawFullScreenQuadCombined(mGraphicsContext, sobel, mScratchTex0);

    mGraphicsContext->InsertBarrier(backbuffer, D3D12_RESOURCE_STATE_PRESENT);
    mGraphicsContext->FlushBarriers();

    gGraphicsDevice.SubmitContext(mGraphicsContext);
    gGraphicsDevice.EndFrame();
    gGraphicsDevice.Present();

    mDrawQueue.Clear();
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
        if (mat.dirty)
        {
            ShaderMaterial& shaderMat = mappedMaterials[i];
            shaderMat.ambient = mat.ambient;
            shaderMat.specular = mat.specular;
            shaderMat.diffuse = mat.diffuse;
            shaderMat.shininess = mat.shininess;
            shaderMat.dissolve = mat.dissolve;
            shaderMat.ambientMap = mat.ambientMap
                                       ? mat.ambientMap->GetSRVIndex()
                                       : INVALID_TEX_INDEX;
            shaderMat.specularMap = mat.specularMap
                                        ? mat.specularMap->GetSRVIndex()
                                        : INVALID_TEX_INDEX;
            shaderMat.diffuseMap = mat.diffuseMap
                                       ? mat.diffuseMap->GetSRVIndex()
                                       : INVALID_TEX_INDEX;
            shaderMat.shininessMap = mat.shininessMap
                                         ? mat.shininessMap->GetSRVIndex()
                                         : INVALID_TEX_INDEX;
            shaderMat.uvScale = mat.uvScale;
            shaderMat.uvTranslate = mat.uvTranslate;
            mat.dirty = false;
        }
    }
}

void TestApp::Submit(Mesh* mesh, const Math::Mat4& transform, bool shadow)
{
    Math::Mat4 shadowTransform{};
    if (shadow)
    {
        const Math::Vec4 shadowPlane{0.0f, 1.0f, 0.0f, 0.0f};
        const Math::Dir3 toLight = -Math::Dir3{mLights[0].direction};

        shadowTransform = Math::Mat4::Shadow(shadowPlane, toLight) *
                          Math::Mat4::Translate(0.0f, 0.001f, 0.0f);
    }

    for (Submesh& submesh : mesh->submeshes)
    {
        Material& mat = mMaterials[submesh.material];
        const Renderable renderable{.vertexBuffer = mesh->buffers.vertex,
                                    .indexBuffer = mesh->buffers.index,
                                    .material = submesh.material,
                                    .transform = transform,
                                    .indexBegin = submesh.indexBegin,
                                    .indexCount = submesh.indexCount};
        if (shadow)
        {
            const Renderable shadowed{.vertexBuffer = mesh->buffers.vertex,
                                      .indexBuffer = mesh->buffers.index,
                                      .material = mMaterialMap["shadow"_sid],
                                      .transform = transform * shadowTransform,
                                      .indexBegin = submesh.indexBegin,
                                      .indexCount = submesh.indexCount};
            mDrawQueue.shadowed.Append(shadowed);
        }
        if (mat.passType == PassType::Opaque)
        {
            mDrawQueue.opaqueObjects.Append(renderable);
        }
        else if (mat.passType == PassType::Transparent)
        {
            mDrawQueue.transparentObjects.Append(renderable);
        }
        else if (mat.passType == PassType::Mirror)
        {
            mDrawQueue.mirrors.Append(renderable);
            mDrawQueue.transparentObjects.Append(renderable);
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
    }
}

void TestApp::SetFrameConstants(bool mirrored)
{
    auto view = mCamera.GetWorldToView();
    auto reflect = Math::Mat4::Reflect({0.0f, 0.0f, 1.0f});
    if (mirrored)
    {
        view = reflect * view;
    }
    const auto invView = Math::RTInverse(view);
    const auto proj = mCamera.GetViewToProj();
    const auto invProj = Math::InverseProjection(proj);
    const auto viewProj = view * proj;
    const Float3 cameraPos =
        mirrored ? Math::Mult(mCamera.GetPos(), reflect) : mCamera.GetPos();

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

    mGraphicsContext->SetConstantBuffer(
        1, mFrameConstantBuffers[gGraphicsDevice.GetFrameIndex()],
        mConstantBufferOffset);
    mConstantBufferOffset += AlignUp<usize>(sizeof(constants), 256);
}

void TestApp::InitPipelines()
{
    const ArenaScope scope{gScratchAllocator};

    const FileData basicVS =
        gFileSystem.ReadBinaryEntire("Shaders/BasicVS.cso", gScratchAllocator);
    const FileData basicPS =
        gFileSystem.ReadBinaryEntire("Shaders/BasicPS.cso", gScratchAllocator);
    const FileData billboardVS = gFileSystem.ReadBinaryEntire(
        "Shaders/BillboardVS.cso", gScratchAllocator);
    const FileData billboardPS = gFileSystem.ReadBinaryEntire(
        "Shaders/BillboardPS.cso", gScratchAllocator);
    const FileData billboardGS = gFileSystem.ReadBinaryEntire(
        "Shaders/BillboardGS.cso", gScratchAllocator);
    const FileData debugNormalsVS = gFileSystem.ReadBinaryEntire(
        "Shaders/DebugNormalsVS.cso", gScratchAllocator);
    const FileData debugNormalsGS = gFileSystem.ReadBinaryEntire(
        "Shaders/DebugNormalsGS.cso", gScratchAllocator);
    const FileData debugNormalsPS = gFileSystem.ReadBinaryEntire(
        "Shaders/DebugNormalsPS.cso", gScratchAllocator);
    const FileData gaussianBlurCS = gFileSystem.ReadBinaryEntire(
        "Shaders/GaussianBlurCS.cso", gScratchAllocator);
    const FileData bilateralBlurCS = gFileSystem.ReadBinaryEntire(
        "Shaders/BilateralBlurCS.cso", gScratchAllocator);
    const FileData quadVS =
        gFileSystem.ReadBinaryEntire("Shaders/QuadVS.cso", gScratchAllocator);
    const FileData quadPS =
        gFileSystem.ReadBinaryEntire("Shaders/QuadPS.cso", gScratchAllocator);
    const FileData combinePS = gFileSystem.ReadBinaryEntire(
        "Shaders/CombineImagesPS.cso", gScratchAllocator);
    const FileData sobelCS = gFileSystem.ReadBinaryEntire(
        "Shaders/SobelOperatorCS.cso", gScratchAllocator);

    const GraphicsPipelineDesc desc{
        .vertexShader = {.code = basicVS.mem, .codeSize = basicVS.size},
        .pixelShader = {.code = basicPS.mem, .codeSize = basicPS.size},
        .geomShader = {},
        .rasterizerDesc = {.FillMode = D3D12_FILL_MODE_SOLID,
                           .CullMode = D3D12_CULL_MODE_BACK,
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
    billboardDesc.vertexShader = {.code = billboardVS.mem,
                                  .codeSize = billboardVS.size};
    billboardDesc.geomShader = {.code = billboardGS.mem,
                                .codeSize = billboardGS.size};
    billboardDesc.pixelShader = {.code = billboardPS.mem,
                                 .codeSize = billboardPS.size};
    billboardDesc.topology = D3D12_PRIMITIVE_TOPOLOGY_TYPE_POINT;
    billboardDesc.rasterizerDesc.CullMode = D3D12_CULL_MODE_NONE;
    billboardDesc.blendDesc.AlphaToCoverageEnable = TRUE;

    mPipelines["billboard"_sid] =
        gGraphicsDevice.CreateGraphicsPipeline(billboardDesc);

    GraphicsPipelineDesc showNormalsDesc = desc;
    showNormalsDesc.vertexShader = {.code = debugNormalsVS.mem,
                                    .codeSize = debugNormalsVS.size};
    showNormalsDesc.geomShader = {.code = debugNormalsGS.mem,
                                  .codeSize = debugNormalsGS.size};
    showNormalsDesc.pixelShader = {.code = debugNormalsPS.mem,
                                   .codeSize = debugNormalsPS.size};
    showNormalsDesc.topology = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;

    mPipelines["debug_normals"_sid] =
        gGraphicsDevice.CreateGraphicsPipeline(showNormalsDesc);

    mPipelines["gaussian_blur"_sid] = gGraphicsDevice.CreateComputePipeline(
        {.computeShader = {.code = gaussianBlurCS.mem,
                           .codeSize = gaussianBlurCS.size}});

    mPipelines["bilateral_blur"_sid] = gGraphicsDevice.CreateComputePipeline(
        {.computeShader = {.code = bilateralBlurCS.mem,
                           .codeSize = bilateralBlurCS.size}});

    GraphicsPipelineDesc quadDesc = desc;
    quadDesc.vertexShader = {.code = quadVS.mem, .codeSize = quadVS.size};
    quadDesc.pixelShader = {.code = quadPS.mem, .codeSize = quadPS.size};
    quadDesc.depthStencilDesc.DepthEnable = FALSE;
    quadDesc.sampleDesc.Count = 1;

    mPipelines["quad"_sid] = gGraphicsDevice.CreateGraphicsPipeline(quadDesc);

    GraphicsPipelineDesc combineDesc = quadDesc;
    combineDesc.pixelShader = {.code = combinePS.mem,
                               .codeSize = combinePS.size};
    mPipelines["combined"] =
        gGraphicsDevice.CreateGraphicsPipeline(combineDesc);
    mPipelines["sobel"] = gGraphicsDevice.CreateComputePipeline(
        {.computeShader = {.code = sobelCS.mem, .codeSize = sobelCS.size}});
}

Mesh* TestApp::CreateMesh(const Obj::Model& model)
{
    const usize materialAdd = mMaterials.Size();
    for (const Obj::Material& objMat : model.materials)
    {
        Material& mat = CreateMaterial(objMat.name);
        mat.ambient = objMat.ambient;
        mat.diffuse = objMat.diffuse;
        mat.specular = objMat.specular;
        mat.shininess = objMat.shininess;
        mat.dissolve = objMat.dissolve;
        mat.ambientMap = nullptr;
        mat.specularMap = nullptr;
        mat.diffuseMap = nullptr;
        mat.shininessMap = nullptr;
    }

    DynArray<Submesh> submeshes(model.submeshes.Size());
    for (usize i = 0; i < submeshes.Size(); i++)
    {
        submeshes[i].indexBegin = model.submeshes[i].indexBegin;
        submeshes[i].indexCount = model.submeshes[i].indexCount;
        submeshes[i].material = model.submeshes[i].materialIndex + materialAdd;
    }

    return new Mesh{.buffers = UploadMeshData(model.vertices, model.indices),
                    .submeshes = Move(submeshes)};
}

Material& TestApp::CreateMaterial(StringID name)
{
    if (auto it = mMaterialMap.Find(name); it != mMaterialMap.end())
        return mMaterials[it->second];
    mMaterialMap.Insert(name, mMaterials.Size());
    mMaterials.Append({});
    Material& mat = mMaterials.Back();
    mat.InitDefault();
    return mat;
}

MeshBuffers TestApp::UploadMeshData(Span<const Vertex> vertices,
                                    Span<const u16> indices)
{
    const usize vertexSize = vertices.Size() * sizeof(Vertex);
    const usize indexSize = indices.Size() * sizeof(u16);

    GPUBuffer* vertexBuffer =
        gGraphicsDevice.CreateBuffer({.size = vertexSize,
                                      .stride = sizeof(Vertex),
                                      .viewFlags = BufferView_Srv,
                                      .access = BufferAccess::GPULocal});
    GPUBuffer* indexBuffer =
        gGraphicsDevice.CreateBuffer({.size = indexSize,
                                      .stride = sizeof(u16),
                                      .viewFlags = BufferView_None,
                                      .access = BufferAccess::GPULocal});

    const UploadContext ctx =
        gGraphicsDevice.GetUploadBuffer().ResourceUploadBegin(
            vertexSize + indexSize, 0);
    memcpy(ctx.mapped, vertices.Data(), vertexSize);
    memcpy(ctx.mapped + vertexSize, indices.Data(), indexSize);
    ctx.cmdList->CopyBufferRegion(vertexBuffer->resource, 0, ctx.buffer,
                                  ctx.bufferOffset, vertexSize);
    ctx.cmdList->CopyBufferRegion(indexBuffer->resource, 0, ctx.buffer,
                                  ctx.bufferOffset + vertexSize, indexSize);
    gGraphicsDevice.GetUploadBuffer().ResourceUploadSubmit(ctx);

    return {vertexBuffer, indexBuffer};
}
