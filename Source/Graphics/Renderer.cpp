#include "Renderer.h"
#include "Core/File.h"
#include "Core/Logger.h"
#include "Graphics/GraphicsDevice.h"
#include "Graphics/RenderWorld.h"
#include "Lib/EnumMap.h"

namespace Graphics
{
void Renderer::Init()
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

    mMegaBuffer =
        gGraphicsDevice.CreateBuffer({.size = 256_MB,
                                      .stride = 0,
                                      .viewFlags = BufferView_None,
                                      .access = BufferAccess::GPUUpload});
    constexpr D3D12MA::VIRTUAL_BLOCK_DESC megaBlockDesc{
        .Flags = D3D12MA::VIRTUAL_BLOCK_FLAG_NONE,
        .Size = 256_MB,
        .pAllocationCallbacks = nullptr};
    D3D12MA::CreateVirtualBlock(&megaBlockDesc, &mMegaBlock);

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

    mGraphicsContext = gGraphicsDevice.CreateGraphicsContext();

    const D3D12_INDIRECT_ARGUMENT_DESC indirectArgs[]{
        {.Type = D3D12_INDIRECT_ARGUMENT_TYPE_CONSTANT,
         .Constant = {.RootParameterIndex = 0,
                      .DestOffsetIn32BitValues = 0,
                      .Num32BitValuesToSet = 3}},
        {.Type = D3D12_INDIRECT_ARGUMENT_TYPE_DRAW_INDEXED}};

    const D3D12_COMMAND_SIGNATURE_DESC indirectDesc{
        .ByteStride = sizeof(IndirectDrawArgs),
        .NumArgumentDescs = 3,
        .pArgumentDescs = indirectArgs,
        .NodeMask = 0};

    GetNativeDevice()->CreateCommandSignature(
        &indirectDesc, nullptr, IID_PPV_ARGS(&mIndirectDrawSignature));
}

void Renderer::Shutdown()
{
    gGraphicsDevice.WaitIdle();

    for (auto pipeline : mPipelines)
    {
        gGraphicsDevice.DestroyPipeline(pipeline);
    }

    for (GPUBuffer* buf : mFrameConstantBuffers)
    {
        gGraphicsDevice.DestroyBuffer(buf);
    }
    mMegaBlock->Release();
    gGraphicsDevice.DestroyBuffer(mMegaBuffer);

    gGraphicsDevice.DestroyContext(mGraphicsContext);
    gGraphicsDevice.DestroyTexture(mDepthBuffer);

    gGraphicsDevice.DestroyTexture(mMSAARenderTex);

    gGraphicsDevice.Shutdown();
}

void Renderer::OnResize(int width, int height)
{
    gGraphicsDevice.ResizeDrawWindow(width, height);

    gGraphicsDevice.DestroyTexture(mDepthBuffer);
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

    mMSAARenderTex = gGraphicsDevice.CreateTexture(backDescMSAA, nullptr);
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
        .Alignment = 4,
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

void Renderer::InitPipelines()
{

    const ArenaScope scope{gMemorySystem.GetScratch()};

    auto loadShader = [&](StringView name) -> Shader {
        auto path = String{"Shaders/"}.AppendPath(name).AppendExtension("cso");
        const FileData fileData =
            gFileSystem.ReadBinaryEntire(path, scope.GetArena());
        return {.code = fileData.mem, .codeSize = fileData.size};
    };

    HashTable<String, Shader> shaders{};

    auto getShader = [&](StringView name) -> Shader {
        if (auto it = shaders.Find(name); it != shaders.end())
            return it->second;
        LOG_ERROR("Failed to load shader %s", name.Data());
        return {};
    };

    auto getVSForPass = [&](PassType type) -> Shader {
        switch (type)
        {
        case PassType::Main: return getShader("MeshVS");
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
        default: ASSERT(false); return {};
        }
    };

    for (const auto& entry : gFileSystem.IterateDir("Shaders"))
    {
        if (entry.GetPath().GetExtension() != "cso")
            continue;

        const String name = String{entry.GetPath()}.StripFileExtension();
        shaders.Insert(name, loadShader(name)); //
    }

    mPipelines.Append({});

    constexpr auto blendModeMap = GetBlendModeMap();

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
                        const Shader vs = getVSForPass(passType);
                        const Shader ps =
                            getPSForPass(passType, shaderType, alphaTested);
                        const D3D12_BLEND_DESC blendDesc{
                            .AlphaToCoverageEnable = TRUE,
                            .IndependentBlendEnable = FALSE,
                            .RenderTarget = {{blendModeMap[blendMode]}}};
                        GraphicsPipelineDesc desc{};
                        desc.vertexShader = vs;
                        desc.hullShader = {};
                        desc.domainShader = {};
                        desc.geomShader = {};
                        desc.pixelShader = ps;
                        desc.rasterizerDesc = {
                            .FillMode = D3D12_FILL_MODE_SOLID,
                            .CullMode = doubleSided ? D3D12_CULL_MODE_NONE
                                                    : D3D12_CULL_MODE_FRONT,
                            .FrontCounterClockwise = FALSE,
                            .DepthBias = 0,
                            .DepthBiasClamp = 0.0f,
                            .SlopeScaledDepthBias = 0.0f,
                            .DepthClipEnable = TRUE,
                            .MultisampleEnable = FALSE,
                            .AntialiasedLineEnable = FALSE,
                            .ForcedSampleCount = 0,
                            .ConservativeRaster =
                                D3D12_CONSERVATIVE_RASTERIZATION_MODE_OFF};
                        desc.blendDesc = blendDesc;
                        desc.depthStencilDesc = {
                            .DepthEnable = TRUE,
                            .DepthWriteMask = D3D12_DEPTH_WRITE_MASK_ALL,
                            .DepthFunc = D3D12_COMPARISON_FUNC_LESS,
                            .StencilEnable = FALSE};
                        desc.renderTargetFormats[0] = DX12::BackBufferFormat;
                        desc.numRenderTargets = 1;
                        desc.sampleDesc =
                            DXGI_SAMPLE_DESC{.Count = 4, .Quality = 0};
                        desc.topology = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;

                        Graphics::Pipeline* pipeline =
                            gGraphicsDevice.CreateGraphicsPipeline(desc);

                        const PipelineKey key{
                            .bits = {.passType = passType,
                                     .doubleSided = doubleSided,
                                     .alphaTested = alphaTested,
                                     .shaderType = shaderType,
                                     .blendMode = blendMode,
                                     .reserved = 0}};

                        PipelineIndex idx =
                            static_cast<PipelineIndex>(mPipelines.Size());
                        mPipelines.Append(pipeline);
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
}

void Renderer::DrawRenderWorld(const RenderWorld& world)
{
    mGraphicsContext->SetRenderTargets({&mMSAARenderTex, 1}, mDepthBuffer);
    mGraphicsContext->SetTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    SetFrameConstants(mGraphicsContext, world);

    const MeshPass& pass = world.mMainPass;
    mGraphicsContext->SetIndexBuffer(mMegaBuffer, DXGI_FORMAT_R32_UINT);

    for (const Multibatch& multibatch : pass.multibatches)
    {
        const Batch& first = pass.indirectBatches[multibatch.first];
        Graphics::Pipeline* pipeline = mPipelines[GetPipeline(first.pipeline)];
        mGraphicsContext->SetPipeline(pipeline);

        for (usize i = multibatch.first;
             i < multibatch.first + multibatch.count; i++)
        {
            const Batch& batch = pass.indirectBatches[i];
            const Mesh& mesh = world.mMeshes[batch.submesh.mesh];
            const Submesh& submesh = mesh.submeshes[batch.submesh.submesh];

            const DrawArgs args{
                .firstInstanceIndex = batch.first,
                .materialIndex = static_cast<u32>(batch.material),
                .instanceBufferIndex = pass.instanceBuffer->GetSRVIndex(),
                .vertexBufferIndex = mesh.posView.descriptor.index,
                .normalBufferIndex = mesh.normalView.descriptor.index,
                .tangentBufferIndex = mesh.tangentView.descriptor.index,
                .uvBufferIndex = mesh.uvView.descriptor.index};
            mGraphicsContext->SetPushConstants(args);
            mGraphicsContext->DrawIndexedInstanced(
                submesh.indexCount, batch.count,
                submesh.indexBegin + mesh.indexView.offset / sizeof(u32), 0, 0);
        }
    }
}

void Renderer::EndFrame()
{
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

void Renderer::SetFrameConstants(Graphics::GraphicsContext* ctx,
                                 const RenderWorld& world)
{
    auto view = world.mCamera.GetWorldToView();
    const auto invView = Math::RTInverse(view);
    const auto proj = world.mCamera.GetViewToProj();
    const auto invProj = Math::InverseProjection(proj);
    const auto viewProj = view * proj;
    const Float3 cameraPos = world.mCamera.GetPos();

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
    constants.nearPlane = world.mCamera.GetNearPlane();
    constants.farPlane = world.mCamera.GetFarPlane();
    constants.totalTime = 0;
    constants.deltaTime = 0;
    constants.ambientLight = world.mAmbientLight;
    constants.numLights = static_cast<i32>(world.mLights.Size());
    constants.materialBufferIndex = world.mMaterialBuffer->GetSRVIndex();
    constants.objectBufferIndex = world.mObjectBuffer->GetSRVIndex();

    memcpy(&constants.lights, world.mLights.Data(),
           world.mLights.Size() * sizeof(Light));
    memcpy(mFrameConstantBuffers[gGraphicsDevice.GetFrameIndex()]->mapped +
               mConstantBufferOffset,
           &constants, sizeof(FrameConstants));

    ctx->SetConstantBuffer(
        1, mFrameConstantBuffers[gGraphicsDevice.GetFrameIndex()],
        mConstantBufferOffset);
    mConstantBufferOffset += AlignUp<usize>(sizeof(constants), 256);
}

} // namespace Graphics
