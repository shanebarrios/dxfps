#include "Renderer.h"
#include "Core/AssetManager.h"
#include "Core/Engine.h"
#include "Core/File.h"
#include "Core/Logger.h"
#include "Graphics/Camera.h"
#include "Graphics/GraphicsDevice.h"
#include "Graphics/RenderWorld.h"
#include "Lib/EnumMap.h"

namespace Graphics
{
void Renderer::Init()
{
    gGraphicsDevice.Init();

    mShaderStore.Init();
    InitPipelines();

    for (GPUBuffer& buf : mFrameConstantBuffers)
    {
        gGraphicsDevice.CreateBuffer({.size = TempBufferSize,
                                      .stride = 0,
                                      .viewFlags = BufferView_None,
                                      .access = BufferAccess::GPUUpload},
                                     buf);
    }

    gGraphicsDevice.CreateBuffer({.size = 256_MB,
                                  .stride = 0,
                                  .viewFlags = BufferView_None,
                                  .access = BufferAccess::GPUUpload},
                                 mMegaBuffer);
    constexpr D3D12MA::VIRTUAL_BLOCK_DESC megaBlockDesc{
        .Flags = D3D12MA::VIRTUAL_BLOCK_FLAG_NONE,
        .Size = 256_MB,
        .pAllocationCallbacks = nullptr};
    D3D12MA::CreateVirtualBlock(&megaBlockDesc, &mMegaBlock);

    RecreateScreenTextures();

    gGraphicsDevice.CreateGraphicsContext(mGraphicsContext);
    const Gfx::BufferDesc shBufferDesc{
        .size = sizeof(Float4) * 9,
        .stride = sizeof(Float4),
        .viewFlags =
            static_cast<BufferViewFlags>(BufferView_Srv | BufferView_Uav),
        .access = BufferAccess::GPULocal};
    gGraphicsDevice.CreateBuffer(shBufferDesc, mSHBuffer);

    mSSSPass.Init();
    mDebugUI.Init();
}

void Renderer::Shutdown()
{
    gGraphicsDevice.WaitIdle();

    mSSSPass.Shutdown();
    mDebugUI.Shutdown();
    for (Pipeline& pipeline : mObjectPipelines)
    {
        gGraphicsDevice.DestroyPipeline(pipeline);
    }
    gGraphicsDevice.DestroyPipeline(mColoredCubePipeline);
    gGraphicsDevice.DestroyPipeline(mIrradiancePrefilterPipeline);
    gGraphicsDevice.DestroyPipeline(mSkyboxPipeline);
    gGraphicsDevice.DestroyPipeline(mToneMapPipeline);
    gGraphicsDevice.DestroyPipeline(mCompositePipeline);

    for (GPUBuffer& buf : mFrameConstantBuffers)
    {
        gGraphicsDevice.DestroyBuffer(buf);
    }
    mMegaBlock->Release();
    gGraphicsDevice.DestroyBuffer(mMegaBuffer);

    gGraphicsDevice.DestroyContext(mGraphicsContext);
    gGraphicsDevice.DestroyTexture(mDepthBuffer);

    for (auto& tex : mGBuffer)
    {
        gGraphicsDevice.DestroyTexture(tex);
    }
    for (auto& tex : mTmpScreenTextures)
    {
        gGraphicsDevice.DestroyTexture(tex);
    }

    gGraphicsDevice.DestroyTexture(mLDRTex);

    gGraphicsDevice.DestroyBuffer(mSHBuffer);

    mShaderStore.Shutdown();

    gGraphicsDevice.Shutdown();
}

void Renderer::OnResize(int width, int height)
{
    gGraphicsDevice.ResizeDrawWindow(width, height);

    RecreateScreenTextures();
}

PipelineIndex Renderer::GetPipeline(PipelineKey key)
{
    auto it = mPipelineMap.Find(key);
    if (it == mPipelineMap.end())
        return 0;
    return it->second;
}

MeshSuballocation Renderer::SuballocateMesh(usize size)
{
    const D3D12MA::VIRTUAL_ALLOCATION_DESC allocDesc{
        .Flags = D3D12MA::VIRTUAL_ALLOCATION_FLAG_NONE,
        .Size = size,
        .Alignment = 16,
        .pPrivateData = nullptr};
    D3D12MA::VirtualAllocation alloc;
    UINT64 allocOffset;
    if (FAILED(mMegaBlock->Allocate(&allocDesc, &alloc, &allocOffset)))
    {
        LOG_ERROR("Failed to suballocate out of buffer");
        return {};
    }
    return {alloc, allocOffset, size};
}

void Renderer::FreeMeshSuballocation(MeshSuballocation& alloc)
{
    mMegaBlock->FreeAllocation(alloc.alloc);
    alloc = {};
}

static constexpr EnumMap<BlendMode, D3D12_RENDER_TARGET_BLEND_DESC>
GetBlendModeMap()
{
    EnumMap<BlendMode, D3D12_RENDER_TARGET_BLEND_DESC> map{};
    map[BlendMode::Opaque].BlendEnable = FALSE;
    map[BlendMode::Opaque].RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_ALL;
    map[BlendMode::Alpha] = {.BlendEnable = TRUE,
                             .LogicOpEnable = FALSE,
                             .SrcBlend = D3D12_BLEND_SRC_ALPHA,
                             .DestBlend = D3D12_BLEND_INV_SRC_ALPHA,
                             .BlendOp = D3D12_BLEND_OP_ADD,
                             .SrcBlendAlpha = D3D12_BLEND_ONE,
                             .DestBlendAlpha = D3D12_BLEND_INV_SRC_ALPHA,
                             .BlendOpAlpha = D3D12_BLEND_OP_ADD,
                             .LogicOp = D3D12_LOGIC_OP_NOOP,
                             .RenderTargetWriteMask =
                                 D3D12_COLOR_WRITE_ENABLE_ALL};
    map[BlendMode::Additive] = {.BlendEnable = TRUE,
                                .LogicOpEnable = FALSE,
                                .SrcBlend = D3D12_BLEND_SRC_ALPHA,
                                .DestBlend = D3D12_BLEND_ONE,
                                .BlendOp = D3D12_BLEND_OP_ADD,
                                .SrcBlendAlpha = D3D12_BLEND_ONE,
                                .DestBlendAlpha = D3D12_BLEND_ONE,
                                .BlendOpAlpha = D3D12_BLEND_OP_ADD,
                                .LogicOp = D3D12_LOGIC_OP_NOOP,
                                .RenderTargetWriteMask =
                                    D3D12_COLOR_WRITE_ENABLE_ALL};
    map[BlendMode::Premultiplied] = {
        .BlendEnable = TRUE,
        .LogicOpEnable = FALSE,
        .SrcBlend = D3D12_BLEND_ONE,
        .DestBlend = D3D12_BLEND_INV_SRC_ALPHA,
        .BlendOp = D3D12_BLEND_OP_ADD,
        .SrcBlendAlpha = D3D12_BLEND_ONE,
        .DestBlendAlpha = D3D12_BLEND_INV_SRC_ALPHA,
        .BlendOpAlpha = D3D12_BLEND_OP_ADD,
        .LogicOp = D3D12_LOGIC_OP_NOOP,
        .RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_ALL};
    map[BlendMode::Multiply] = {.BlendEnable = TRUE,
                                .LogicOpEnable = FALSE,
                                .SrcBlend = D3D12_BLEND_DEST_COLOR,
                                .DestBlend = D3D12_BLEND_ZERO,
                                .BlendOp = D3D12_BLEND_OP_ADD,
                                .SrcBlendAlpha = D3D12_BLEND_ONE,
                                .DestBlendAlpha = D3D12_BLEND_ZERO,
                                .BlendOpAlpha = D3D12_BLEND_OP_ADD,
                                .LogicOp = D3D12_LOGIC_OP_NOOP,
                                .RenderTargetWriteMask =
                                    D3D12_COLOR_WRITE_ENABLE_ALL};
    return map;
}

// 100
// 1.5

static constexpr auto BlendModeMap = GetBlendModeMap();

static constexpr D3D12_RASTERIZER_DESC RasterizerDescDefault{
    .FillMode = D3D12_FILL_MODE_SOLID,
    .CullMode = D3D12_CULL_MODE_BACK,
    .FrontCounterClockwise = FALSE,
    .DepthBias = 0,
    .DepthBiasClamp = 0.0f,
    .SlopeScaledDepthBias = 0.0f,
    .DepthClipEnable = TRUE,
    .MultisampleEnable = FALSE,
    .AntialiasedLineEnable = FALSE,
    .ForcedSampleCount = 0,
    .ConservativeRaster = D3D12_CONSERVATIVE_RASTERIZATION_MODE_OFF};

static constexpr D3D12_RASTERIZER_DESC RasterizerDescNoCull{
    .FillMode = D3D12_FILL_MODE_SOLID,
    .CullMode = D3D12_CULL_MODE_NONE,
    .FrontCounterClockwise = FALSE,
    .DepthBias = 0,
    .DepthBiasClamp = 0.0f,
    .SlopeScaledDepthBias = 0.0f,
    .DepthClipEnable = TRUE,
    .MultisampleEnable = FALSE,
    .AntialiasedLineEnable = FALSE,
    .ForcedSampleCount = 0,
    .ConservativeRaster = D3D12_CONSERVATIVE_RASTERIZATION_MODE_OFF};

static constexpr D3D12_BLEND_DESC BlendDescOpaque{
    .AlphaToCoverageEnable = FALSE,
    .IndependentBlendEnable = FALSE,
    .RenderTarget = {{BlendModeMap[BlendMode::Opaque]}}};

static constexpr D3D12_DEPTH_STENCIL_DESC DepthStencilDescDefault{
    .DepthEnable = TRUE,
    .DepthWriteMask = D3D12_DEPTH_WRITE_MASK_ALL,
    .DepthFunc = D3D12_COMPARISON_FUNC_LESS,
    .StencilEnable = FALSE};

void Renderer::InitPipelines()
{
    auto getShader = [&](StringID name) -> Shader {
        return mShaderStore.GetShader(name);
    };

    auto getVSForPass = [&](PassType type, bool alphaTested) -> Shader {
        switch (type)
        {
        case PassType::Main: 
        case PassType::Transparent:
            return getShader("MeshVS");
        case PassType::Shadow:
            return alphaTested ? getShader("ShadowAlphaTestedVS")
                               : getShader("PassThroughVS");
        default: ASSERT(false); return {};
        }
    };

    auto getPSForPass = [&](PassType passType, ShaderType shaderType,
                            bool alphaTested) -> Shader {
        switch (passType)
        {
        case PassType::Main:
            switch (shaderType)
            {
            case ShaderType::PBR:
                return alphaTested ? getShader("PBRAlphaTestedPS")
                                   : getShader("PBRPS");
            default: ASSERT(false); return {};
            }
        case PassType::Transparent:
            switch (shaderType) 
            {
            case ShaderType::PBR:
                return alphaTested ? getShader("PBRAlphaTestedForwardPS")
                                   : getShader("PBRForwardPS");
            default:
                ASSERT(false); return {};
            }
        case PassType::Shadow:
            if (alphaTested)
                return getShader("ShadowAlphaTestedPS");
            else
                return Shader{};
        default: ASSERT(false); return {};
        }
    };

    gGraphicsDevice.CreateGraphicsPipeline(
        {.vertexShader = getShader("CubeVS"),
         .pixelShader = getShader("ColorPS"),
         .rasterizerDesc = RasterizerDescDefault,
         .blendDesc = BlendDescOpaque,

         .depthStencilDesc = DepthStencilDescDefault,
         .renderTargetFormats = {DX12::HDRFormat},
         .depthStencilFormat = DX12::DepthStencilFormat,
         .numRenderTargets = 1,
         .sampleDesc = {.Count = 1, .Quality = 0},
         .topology = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE},
        mColoredCubePipeline);

    Graphics::GraphicsPipelineDesc skyPipelineDesc{};
    skyPipelineDesc.vertexShader = getShader("QuadVS");
    skyPipelineDesc.pixelShader = getShader("SkyboxPS");
    skyPipelineDesc.rasterizerDesc = RasterizerDescNoCull;
    skyPipelineDesc.blendDesc = BlendDescOpaque;
    skyPipelineDesc.depthStencilDesc = {
        .DepthEnable = TRUE,
        .DepthWriteMask = D3D12_DEPTH_WRITE_MASK_ZERO,
        .DepthFunc = D3D12_COMPARISON_FUNC_LESS_EQUAL,
        .StencilEnable = FALSE};
    skyPipelineDesc.sampleDesc = {.Count = 1, .Quality = 0};
    skyPipelineDesc.renderTargetFormats[0] = DX12::HDRFormat;
    skyPipelineDesc.depthStencilFormat = DX12::DepthStencilFormat;
    skyPipelineDesc.numRenderTargets = 1;
    skyPipelineDesc.topology = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;

    gGraphicsDevice.CreateGraphicsPipeline(skyPipelineDesc, mSkyboxPipeline);

    gGraphicsDevice.CreateComputePipeline(
        {.computeShader = getShader("IrradiancePrefilterCS")},
        mIrradiancePrefilterPipeline);
    gGraphicsDevice.CreateComputePipeline(
        {.computeShader = getShader("ToneMapCS")}, mToneMapPipeline);
    gGraphicsDevice.CreateComputePipeline(
        {.computeShader = getShader("CompositeCS")}, mCompositePipeline);

    mObjectPipelines.Append({});

    for (PassType passType : EnumRange<PassType>{})
    {
        for (u32 doubleSided = 0; doubleSided <= 1; doubleSided++)
        {
            for (ShaderType shaderType : EnumRange<ShaderType>{})
            {
                for (BlendMode blendMode : EnumRange<BlendMode>{})
                {
                    for (u32 alphaTested = 0; alphaTested <= 1; alphaTested++)
                    {
                        const Shader vs = getVSForPass(passType, alphaTested);
                        const Shader ps =
                            getPSForPass(passType, shaderType, alphaTested);
                        const D3D12_BLEND_DESC blendDesc{
                            .AlphaToCoverageEnable = FALSE,
                            .IndependentBlendEnable = FALSE,
                            .RenderTarget = {{BlendModeMap[blendMode]}}};
                        GraphicsPipelineDesc desc{};
                        desc.vertexShader = vs;
                        desc.hullShader = {};
                        desc.domainShader = {};
                        desc.geomShader = {};
                        desc.pixelShader = ps;
                        desc.rasterizerDesc = {
                            .FillMode = D3D12_FILL_MODE_SOLID,
                            .CullMode = doubleSided ? D3D12_CULL_MODE_NONE
                                                    : D3D12_CULL_MODE_BACK,
                            .FrontCounterClockwise = FALSE,
                            .DepthBias = passType == PassType::Shadow ? 100 : 0,
                            .DepthBiasClamp = 0.0f,
                            .SlopeScaledDepthBias =
                                passType == PassType::Shadow ? 1.5f : 0.0f,
                            .DepthClipEnable = TRUE,
                            .MultisampleEnable = FALSE,
                            .AntialiasedLineEnable = FALSE,
                            .ForcedSampleCount = 0,
                            .ConservativeRaster =
                                D3D12_CONSERVATIVE_RASTERIZATION_MODE_OFF};
                        if (passType == PassType::Shadow && !doubleSided)
                        {
                            desc.rasterizerDesc.CullMode =
                                D3D12_CULL_MODE_FRONT;
                        }

                        desc.blendDesc = blendDesc;
                        desc.depthStencilDesc = {
                            .DepthEnable = TRUE,
                            .DepthWriteMask = D3D12_DEPTH_WRITE_MASK_ALL,
                            .DepthFunc = D3D12_COMPARISON_FUNC_LESS,
                            .StencilEnable = FALSE};
                        if (passType == PassType::Shadow)
                        {
                            desc.numRenderTargets = 0;
                            desc.renderTargetFormats[0] = DXGI_FORMAT_UNKNOWN;
                            desc.depthStencilFormat = DXGI_FORMAT_D32_FLOAT;
                            desc.sampleDesc = {.Count = 1, .Quality = 0};
                        }
                        else if (passType == PassType::Main)
                        {
                            desc.sampleDesc = {.Count = 1, .Quality = 0};
                            desc.renderTargetFormats[GBufferSlot::Diffuse] =
                                DX12::HDRFormat;
                            desc.renderTargetFormats[GBufferSlot::Specular] =
                                DX12::HDRFormat;
                            desc.renderTargetFormats[GBufferSlot::Albedo] =
                                DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
                            desc.depthStencilFormat = DX12::DepthStencilFormat;
                            desc.numRenderTargets = GBufferSlot::Count;
                        }
                        else if (passType == PassType::Transparent)
                        {
                            desc.sampleDesc = {.Count = 1, .Quality = 0};
                            desc.renderTargetFormats[0] = DX12::HDRFormat;
                            desc.depthStencilFormat = DX12::DepthStencilFormat;
                            desc.numRenderTargets = 1;
                            desc.depthStencilDesc.DepthWriteMask =
                                D3D12_DEPTH_WRITE_MASK_ZERO;
                        }

                        desc.topology = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;

                        Graphics::Pipeline pipeline{};
                        gGraphicsDevice.CreateGraphicsPipeline(desc, pipeline);

                        const PipelineKey key{
                            .bits = {.passType = passType,
                                     .doubleSided = doubleSided,
                                     .alphaTested = alphaTested,
                                     .shaderType = shaderType,
                                     .blendMode = blendMode,
                                     .reserved = 0}};

                        PipelineIndex idx =
                            static_cast<PipelineIndex>(mObjectPipelines.Size());
                        mObjectPipelines.Append(pipeline);
                        mPipelineMap.Insert(key, idx);
                    }
                }
            }
        }
    }
}

void Renderer::BeginFrame()
{
    gGraphicsDevice.BeginFrame();

    mConstantBufferOffset = 0;
    mGraphicsContext.Reset();

    if (mDebugUIEnabled)
        mDebugUI.BeginFrame(mGraphicsContext);

    for (auto& tex : mGBuffer)
    {
        mGraphicsContext.InsertBarrier(&tex,
                                       D3D12_RESOURCE_STATE_RENDER_TARGET);
    }
    for (auto& tex : mTmpScreenTextures)
    {
        mGraphicsContext.InsertBarrier(&tex,
                                       D3D12_RESOURCE_STATE_RENDER_TARGET);
    }
    mGraphicsContext.InsertBarrier(&mDepthBuffer,
                                   D3D12_RESOURCE_STATE_DEPTH_WRITE);
    mGraphicsContext.FlushBarriers();

    for (auto& tex : mTmpScreenTextures)
    {
        mGraphicsContext.ClearRenderTarget(&tex, RGBA32F{});
    }

    mGraphicsContext.FlushBarriers();
}

void Renderer::DrawRenderWorld(RenderWorld& world)
{
    GraphicsContext& ctx = mGraphicsContext;
    ctx.SetTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    SetFrameConstants(ctx, world);
    DrawShadowPass(world, ctx);
    DrawMainPass(world, ctx);

    Texture* specular[] = {&mGBuffer[GBufferSlot::Specular]};
    ctx.SetRenderTargets(specular, &mDepthBuffer);

    DrawColoredCube(ctx, {1.0f, 0.0f, 0.0f},
                    Math::Mat4::Scale(0.01f, 0.01f, 0.01f) *
                        Math::Mat4::Translate(0.0f, 0.1f, 0.0f));

    DrawSkybox(world, ctx);
    Texture& diffuse = mSSSPass.Record(ctx, mGBuffer[GBufferSlot::Diffuse],
                                       mDepthBuffer, GetTmpScreenTex());
    mColorTex = &Composite(
        ctx, diffuse, *specular[0], mGBuffer[GBufferSlot::Albedo],
        GetTmpScreenTex(diffuse, *specular[0], mGBuffer[GBufferSlot::Albedo]));
    
    DrawTransparentPass(world, ctx);
}

void Renderer::DrawShadowPass(RenderWorld& world, GraphicsContext& ctx)
{
    const Viewport viewport{.rect = {0.0f, 0.0f, 1024.0f, 1024.0f},
                            .minDepth = 0.0f,
                            .maxDepth = 1.0f};
    ctx.SetViewports({&viewport, 1});
    const RectInt scissors{.x = 0, .y = 0, .width = 1024, .height = 1024};
    ctx.SetScissorRects({&scissors, 1});

    for (Light& light : world.mLights)
    {
        ctx.InsertBarrier(&light.depthTex, D3D12_RESOURCE_STATE_DEPTH_WRITE);
    }

    ctx.FlushBarriers();
    for (const ShadowPass& shadowPass : world.mShadowPasses)
    {
        ctx.ClearDepthStencil(shadowPass.depthTex, 1.0f, 0);

        ctx.SetRenderTargets({}, shadowPass.depthTex);
        CameraConstants constants{};
        constants.viewProj = shadowPass.viewProj;
        memcpy(mFrameConstantBuffers[gGraphicsDevice.GetFrameIndex()].mapped +
                   mConstantBufferOffset,
               &constants, sizeof(constants));
        ctx.SetConstantBuffer(
            1, &mFrameConstantBuffers[gGraphicsDevice.GetFrameIndex()],
            mConstantBufferOffset);
        mConstantBufferOffset += AlignUp(sizeof(constants), 256);
        DrawMeshPass(world, shadowPass, ctx);
    }
}

void Renderer::DrawMainPass(RenderWorld& world, GraphicsContext& ctx)
{
    StaticArr<Texture*, GBufferSlot::Count> targets{};
    for (auto& tex : mGBuffer)
    {
        targets.Append(&tex);
    }
    ctx.SetRenderTargets(targets, &mDepthBuffer);
    const Viewport viewport{
        .rect = {0.0f, 0.0f,
                 static_cast<float>(gGraphicsDevice.GetDisplayWidth()),
                 static_cast<float>(gGraphicsDevice.GetDisplayHeight())},
        .minDepth = 0.0f,
        .maxDepth = 1.0f};
    ctx.SetViewports({&viewport, 1});
    const RectInt scissors{
        .x = 0,
        .y = 0,
        .width = static_cast<int>(gGraphicsDevice.GetDisplayWidth()),
        .height = static_cast<int>(gGraphicsDevice.GetDisplayHeight())};
    ctx.SetScissorRects({&scissors, 1});
    for (auto& tex : mGBuffer)
    {
        ctx.ClearRenderTarget(&tex, RGBA32F{});
    }
    ctx.ClearDepthStencil(&mDepthBuffer, 1.0f, 0);
    for (Light& light : world.mLights)
    {
        ctx.InsertBarrier(&light.depthTex,
                          D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
    }
    ctx.FlushBarriers();

    SetCameraConstants(ctx, world.mCamera);
    DrawMeshPass(world, world.mMainPass, ctx);
}

void Renderer::DrawTransparentPass(RenderWorld& world, GraphicsContext& ctx) 
{
    Texture* targets[] = {mColorTex};
    ctx.SetRenderTargets(targets, &mDepthBuffer);
    const Viewport viewport{
        .rect = {0.0f, 0.0f,
                 static_cast<float>(gGraphicsDevice.GetDisplayWidth()),
                 static_cast<float>(gGraphicsDevice.GetDisplayHeight())},
        .minDepth = 0.0f,
        .maxDepth = 1.0f};
    ctx.SetViewports({&viewport, 1});
    const RectInt scissors{
        .x = 0,
        .y = 0,
        .width = static_cast<int>(gGraphicsDevice.GetDisplayWidth()),
        .height = static_cast<int>(gGraphicsDevice.GetDisplayHeight())};
    ctx.SetScissorRects({&scissors, 1});
    ctx.InsertBarrier(mColorTex, D3D12_RESOURCE_STATE_RENDER_TARGET);
    ctx.InsertBarrier(&mDepthBuffer, D3D12_RESOURCE_STATE_DEPTH_WRITE);
    ctx.FlushBarriers();
    ctx.SetTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    DrawMeshPass(world, world.mTransparentPass, ctx);
}

void Renderer::DrawMeshPass(RenderWorld& world, const MeshPass& pass,
                            Graphics::GraphicsContext& ctx)
{
    ctx.SetIndexBuffer(&mMegaBuffer, DXGI_FORMAT_R32_UINT);

    for (const Multibatch& multibatch : pass.multibatches)
    {
        const Batch& first = pass.indirectBatches[multibatch.first];
        Graphics::Pipeline& pipeline =
            mObjectPipelines[GetPipeline(first.pipeline)];
        ctx.SetPipeline(&pipeline);

        for (usize i = multibatch.first;
             i < multibatch.first + multibatch.count; i++)
        {
            const Batch& batch = pass.indirectBatches[i];
            const Mesh& mesh = *batch.submesh.mesh;
            const Submesh& submesh = mesh.submeshes[batch.submesh.submesh];

            const DrawArgs args{
                .firstInstanceIndex = batch.first,
                .materialIndex = batch.material ? batch.material.index
                                                : static_cast<u32>(-1),
                .instanceBufferIndex =
                    world.mInstanceBuffer[gGraphicsDevice.GetFrameIndex()]
                        .GetSRVIndex()};
            ctx.SetPushConstants(args);
            ctx.DrawIndexedInstanced(
                submesh.indexCount, batch.count,
                submesh.indexBegin + mesh.indexView.offset / sizeof(u32), 0, 0);
            Engine::frameStats.drawCallCount++;
            Engine::frameStats.triangleCount +=
                batch.count * submesh.indexCount / 3;
        }
    }
}

void Renderer::DrawSkybox(RenderWorld& world, Graphics::GraphicsContext& ctx)
{
    ctx.SetPipeline(&mSkyboxPipeline);
    struct Constants
    {
        u32 skyboxTex;
        float exposure;
    };
    AssetHandle<Texture> cubeTex = world.mRadianceCubemap;
    const Constants constants{.skyboxTex = cubeTex->GetSRVIndex(), .exposure = std::exp2f(world.mEnvironmentExposure)};

    ctx.SetPushConstants(constants);
    ctx.SetTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
    ctx.InsertBarrier(cubeTex.Get(),
                      D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
    ctx.FlushBarriers();
    ctx.DrawInstanced(4, 1, 0, 0);
}

void Renderer::DrawColoredCube(Graphics::GraphicsContext& ctx, Float3 color,
                               const Math::Mat4& transform)
{
    ctx.SetPipeline(&mColoredCubePipeline);

    struct Constants
    {
        Math::Mat4 transform;
        Float4 color;
    };
    const Constants constants{.transform = transform,
                              .color = {color.x, color.y, color.z, 1.0f}};

    ctx.SetPushConstants(constants);
    ctx.DrawInstanced(36, 1, 0, 0);
}

Graphics::Texture& Renderer::Composite(Graphics::GraphicsContext& ctx,
                                       Graphics::Texture& diffuse,
                                       Graphics::Texture& specular,
                                       Graphics::Texture& albedo,
                                       Graphics::Texture& out)
{
    ctx.SetPipeline(&mCompositePipeline);
    ctx.InsertBarrier(&diffuse, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE);
    ctx.InsertBarrier(&specular,
                      D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE);
    ctx.InsertBarrier(&albedo, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE);
    ctx.InsertBarrier(&out, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    ctx.FlushBarriers();

    struct Constants
    {
        u32 diffuseTex;
        u32 specularTex;
        u32 albedoTex;
        u32 outTex;
    };
    const Constants constants{.diffuseTex = diffuse.GetSRVIndex(),
                              .specularTex = specular.GetSRVIndex(),
                              .albedoTex = albedo.GetSRVIndex(),
                              .outTex = out.GetUAVIndex()};
    ctx.SetPushConstants(&constants, sizeof(constants), 0);
    ctx.Dispatch(Math::CeilingDiv(gGraphicsDevice.GetDisplayWidth(), 16),
                 Math::CeilingDiv(gGraphicsDevice.GetDisplayHeight(), 16), 1);
    return out;
}

Graphics::Texture& Renderer::Postprocess(Graphics::GraphicsContext& ctx,
                                         Graphics::Texture& image)
{
    ctx.SetPipeline(&mToneMapPipeline);

    auto& outTex = mLDRTex;
    ctx.InsertBarrier(&outTex, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    ctx.InsertBarrier(&image, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE);
    ctx.FlushBarriers();

    struct Constants
    {
        u32 inTex;
        u32 outTex;
    };
    const Constants constants{.inTex = image.GetSRVIndex(),
                              .outTex = outTex.GetUAVIndex()};
    ctx.SetPushConstants(&constants, sizeof(constants), 0);
    ctx.Dispatch(Math::CeilingDiv(gGraphicsDevice.GetDisplayWidth(), 16),
                 Math::CeilingDiv(gGraphicsDevice.GetDisplayHeight(), 16), 1);
    return outTex;
}

void Renderer::LoadWorld(const RenderWorld& world)
{
    mGraphicsContext.Reset();
    mGraphicsContext.SetPipeline(&mIrradiancePrefilterPipeline);

    struct Constants
    {
        u32 cubeTex;
        u32 outSH;
        float exposure;
    };

    AssetHandle<Texture> cubeTex = world.mRadianceCubemap;
    const Constants constants{.cubeTex = cubeTex->GetSRVIndex(),
                              .outSH = mSHBuffer.GetUAVIndex(), .exposure = std::exp2f(world.mEnvironmentExposure)};

    mGraphicsContext.SetPushConstants(&constants, sizeof(constants), 0);
    mGraphicsContext.InsertBarrier(
        cubeTex.Get(), D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE);
    mGraphicsContext.InsertBarrier(&mSHBuffer,
                                   D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    mGraphicsContext.FlushBarriers();
    mGraphicsContext.Dispatch(1, 1, 1);
    mGraphicsContext.InsertBarrier(
        &mSHBuffer, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE |
                        D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE);
    mGraphicsContext.FlushBarriers();
    gGraphicsDevice.SubmitContext(&mGraphicsContext);
}

void Renderer::EndFrame()
{
    Graphics::Texture& backbuffer = gGraphicsDevice.GetBackbuffer();

    Graphics::Texture& image = Postprocess(mGraphicsContext, *mColorTex);

    mGraphicsContext.InsertBarrier(&image, D3D12_RESOURCE_STATE_COPY_SOURCE);
    mGraphicsContext.InsertBarrier(&backbuffer, D3D12_RESOURCE_STATE_COPY_DEST);
    mGraphicsContext.FlushBarriers();
    mGraphicsContext.CopyResource(&backbuffer, &image);

    if (mDebugUIEnabled)
    {
        mGraphicsContext.InsertBarrier(&backbuffer,
                                       D3D12_RESOURCE_STATE_RENDER_TARGET);
        mGraphicsContext.FlushBarriers();

        Texture* targets[] = {&backbuffer};
        mGraphicsContext.SetRenderTargets(targets, nullptr);
        mDebugUI.EndFrame(mGraphicsContext);
    }

    mGraphicsContext.InsertBarrier(&backbuffer, D3D12_RESOURCE_STATE_PRESENT);
    mGraphicsContext.FlushBarriers();
    gGraphicsDevice.SubmitContext(&mGraphicsContext);
    gGraphicsDevice.EndFrame();
    gGraphicsDevice.Present();

    mColorTex = nullptr;
}

void Renderer::SetFrameConstants(Graphics::GraphicsContext& ctx,
                                 const RenderWorld& world)
{
    FrameConstants constants{};
    constants.totalTime = 0;
    constants.deltaTime = 0;
    constants.ambientLight = world.mAmbientLight;
    constants.numLights = static_cast<i32>(world.mLights.Size());
    constants.materialBufferIndex = world.mMaterialBuffer.GetSRVIndex();
    constants.objectBufferIndex = world.mObjectBuffer.GetSRVIndex();
    constants.shIndex = mSHBuffer.GetSRVIndex();

    for (u32 i = 0; i < world.mLights.Size(); i++)
    {
        const Light& light = world.mLights[i];
        ShaderLight& shaderLight = constants.lights[i];
        shaderLight.color = light.color;
        shaderLight.position = light.position;
        shaderLight.direction = light.direction;
        shaderLight.type = light.type;
        shaderLight.cosInner = light.cosInner;
        shaderLight.cosOuter = light.cosOuter;
        shaderLight.depthTex = light.depthTex.GetSRVIndex();
        shaderLight.matrix = light.matrix;
    }

    memcpy(mFrameConstantBuffers[gGraphicsDevice.GetFrameIndex()].mapped +
               mConstantBufferOffset,
           &constants, sizeof(FrameConstants));

    ctx.SetConstantBuffer(
        2, &mFrameConstantBuffers[gGraphicsDevice.GetFrameIndex()],
        mConstantBufferOffset);
    mConstantBufferOffset += AlignUp<usize>(sizeof(constants), 256);
}

void Renderer::SetCameraConstants(Graphics::GraphicsContext& ctx,
                                  const Camera& camera)
{
    auto view = camera.GetWorldToView();
    const auto invView = Math::RTInverse(view);
    const auto proj = camera.GetViewToProj();
    const auto invProj = Math::InverseProjection(proj);
    const auto viewProj = view * proj;
    const Float3 cameraPos = camera.GetPos();

    CameraConstants constants{};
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
    constants.nearPlane = camera.GetNearPlane();
    constants.farPlane = camera.GetFarPlane();

    memcpy(mFrameConstantBuffers[gGraphicsDevice.GetFrameIndex()].mapped +
               mConstantBufferOffset,
           &constants, sizeof(constants));

    ctx.SetConstantBuffer(
        1, &mFrameConstantBuffers[gGraphicsDevice.GetFrameIndex()],
        mConstantBufferOffset);
    mConstantBufferOffset += AlignUp<usize>(sizeof(constants), 256);
}

void Renderer::RecreateScreenTextures()
{
    gGraphicsDevice.DestroyTexture(mDepthBuffer);
    for (auto& tex : mGBuffer)
    {
        gGraphicsDevice.DestroyTexture(tex);
    }
    for (auto& tex : mTmpScreenTextures)
    {
        gGraphicsDevice.DestroyTexture(tex);
    }
    gGraphicsDevice.DestroyTexture(mLDRTex);

    const TextureDesc depthDesc{
        .resourceDesc = {.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D,
                         .Alignment = 0,
                         .Width = gGraphicsDevice.GetDisplayWidth(),
                         .Height = gGraphicsDevice.GetDisplayHeight(),
                         .DepthOrArraySize = 1,
                         .MipLevels = 1,
                         .Format = DXGI_FORMAT_R24G8_TYPELESS,
                         .SampleDesc = {.Count = 1, .Quality = 0},
                         .Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN,
                         .Flags = D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL},
        .viewFlags = TextureView_Dsv | TextureView_Srv,
        .optimizedClear = {
            ClearValue{.type = ClearValue::DepthStencil,
                       .format = DXGI_FORMAT_D24_UNORM_S8_UINT,
                       .depthStencil = {.depth = 1.0f, .stencil = 0}}}};

    const TextureDesc diffuseSpecularTexDesc{
        .resourceDesc = {.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D,
                         .Alignment = 0,
                         .Width = gGraphicsDevice.GetDisplayWidth(),
                         .Height = gGraphicsDevice.GetDisplayHeight(),
                         .DepthOrArraySize = 1,
                         .MipLevels = 1,
                         .Format = DX12::HDRFormat,
                         .SampleDesc = {.Count = 1, .Quality = 0},
                         .Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN,
                         .Flags = D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET |
                                  D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS},
        .viewFlags = TextureView_Rtv | TextureView_Srv | TextureView_Uav,
        .optimizedClear = ClearValue{.type = ClearValue::Color,
                                     .format = DX12::HDRFormat,
                                     .color = {.value = {}}}};

    TextureDesc albedoTexDesc = diffuseSpecularTexDesc;
    albedoTexDesc.viewFlags = TextureView_Rtv | TextureView_Srv;
    albedoTexDesc.resourceDesc.Flags = D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET;
    albedoTexDesc.resourceDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
    albedoTexDesc.optimizedClear->format = DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;

    TextureDesc tmpScreenTexDesc = diffuseSpecularTexDesc;
    tmpScreenTexDesc.viewFlags = TextureView_Rtv | TextureView_Srv | TextureView_Uav;
    tmpScreenTexDesc.resourceDesc.Flags |=
        D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS | D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET;

    TextureDesc ldrTexDesc = diffuseSpecularTexDesc;
    ldrTexDesc.optimizedClear = {};
    ldrTexDesc.resourceDesc.Format = DX12::SwapchainFormat;
    ldrTexDesc.viewFlags = TextureView_Uav;
    ldrTexDesc.resourceDesc.Flags = D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS;

    gGraphicsDevice.CreateTexture(depthDesc, nullptr, mDepthBuffer);
    gGraphicsDevice.CreateTexture(diffuseSpecularTexDesc, nullptr,
                                  mGBuffer[GBufferSlot::Diffuse]);
    gGraphicsDevice.CreateTexture(diffuseSpecularTexDesc, nullptr,
                                  mGBuffer[GBufferSlot::Specular]);
    gGraphicsDevice.CreateTexture(albedoTexDesc, nullptr,
                                  mGBuffer[GBufferSlot::Albedo]);
    for (auto& tex : mTmpScreenTextures)
    {
        gGraphicsDevice.CreateTexture(tmpScreenTexDesc, nullptr, tex);
    }
    gGraphicsDevice.CreateTexture(ldrTexDesc, nullptr, mLDRTex);
}

void Renderer::ToggleDebugUI(bool enabled)
{
    mDebugUIEnabled = enabled;
}

} // namespace Graphics
