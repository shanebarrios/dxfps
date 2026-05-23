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
static constexpr usize MaxCommands = 256;
static constexpr usize MaxObjects = 10000;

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

    mGraphicsContext = gGraphicsDevice.CreateGraphicsContext();
    mComputeContext = gGraphicsDevice.CreateComputeContext();

    InitScene();
}

void TestApp::Shutdown()
{
    gGraphicsDevice.WaitIdle();

    mScene.Shutdown();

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
    mScene.Init();
    mScene.LoadPrefab(Assets::GetPath("Models/Sponza/Sponza.pfab"));
    mScene.Build();

    gGraphicsDevice.GetUploadBuffer().Flush();
}

void TestApp::Update(const Timer& timer)
{
    mScene.Update(timer);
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

    DrawScene();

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
}

void TestApp::DrawScene()
{
    mGraphicsContext->SetTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    SetFrameConstants(mGraphicsContext);

    auto getPipelineFromKey =
        [&](PipelineKey pipelineKey) -> Graphics::Pipeline* {
        return mPipelines["opaque"];
    };

    const MeshPass& pass = mScene.mMainPass;
    mGraphicsContext->SetIndexBuffer(mScene.mMegaIndexBuffer);

    for (const Multibatch& multibatch : pass.multibatches)
    {
        const IndirectBatch& first = pass.indirectBatches[multibatch.first];
        Graphics::Pipeline* pipeline = getPipelineFromKey(first.pipeline);
        mGraphicsContext->SetPipeline(pipeline);

        for (usize i = multibatch.first;
             i < multibatch.first + multibatch.count; i++)
        {
            const IndirectBatch& batch = pass.indirectBatches[i];
            const MeshView& meshView = mScene.mMegaMeshViews[batch.mesh];

            const DrawArgs args{
                .firstInstanceIndex = batch.first,
                .materialIndex = static_cast<u32>(batch.material),
                .instanceBufferIndex = pass.instanceBuffer->GetSRVIndex()};
            mGraphicsContext->SetPushConstants(args);
            mGraphicsContext->DrawIndexedInstanced(
                meshView.indexCount, batch.count, meshView.firstIndex,
                meshView.firstVertex, 0);
        }
    }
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

void TestApp::SetFrameConstants(Graphics::GraphicsContext* ctx)
{
    auto view = mScene.mCamera.GetWorldToView();
    const auto invView = Math::RTInverse(view);
    const auto proj = mScene.mCamera.GetViewToProj();
    const auto invProj = Math::InverseProjection(proj);
    const auto viewProj = view * proj;
    const Float3 cameraPos = mScene.mCamera.GetPos();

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
    constants.nearPlane = mScene.mCamera.GetNearPlane();
    constants.farPlane = mScene.mCamera.GetFarPlane();
    constants.totalTime = 0;
    constants.deltaTime = 0;
    constants.ambientLight = mScene.mAmbientLight;
    constants.numLights = static_cast<i32>(mScene.mLights.Size());
    constants.materialBufferIndex = mScene.mMaterialBuffer->GetSRVIndex();
    constants.megaVertexBufferIndex = mScene.mMegaVertexBuffer->GetSRVIndex();
    constants.objectBufferIndex = mScene.mObjectBuffer->GetSRVIndex();

    memcpy(&constants.lights, mScene.mLights.Data(),
           mScene.mLights.Size() * sizeof(Light));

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
        shaders.Insert(name, loadShader(name)); //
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
}
