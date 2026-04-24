#include "Renderer.h"
#include "Array.h"
#include "DX12Common.h"
#include "DX12Utils.h"
#include "File.h"
#include "GraphicsDevice.h"
#include "Memory.h"
#include "Scene.h"
#include "Timer.h"
#include "Win32Common.h"

namespace Graphics
{

struct ObjectConstants
{
    Math::Mat4 world;
    Math::Mat4 texTransform;
};

struct FrameConstants
{
    Math::Mat4 view;
    Math::Mat4 invView;
    Math::Mat4 proj;
    Math::Mat4 invProj;
    Math::Mat4 viewProj;
    Math::Mat4 invViewProj;
    Math::Vec4 eyePos;

    Math::Float2 renderTargetSize;
    Math::Float2 invRenderTargetSize;
    float nearPlane;
    float farPlane;
    float totalTime;
    float deltaTime;

    Math::Float4 ambientLight;
    Array<Light, MaxLights> lights;
    i32 numLights;

    float fogStart;
    float fogRange;
    float pad0;
    Math::Float3 fogColor;
};

void Renderer::InitPipelines()
{
    const ArenaScope scope{gScratchAllocator};

    const FileData vsData = FileSystem::Get().ReadBinaryEntire(
        "Shaders\\Basic_vs.cso", gScratchAllocator);
    const FileData psData = FileSystem::Get().ReadBinaryEntire(
        "Shaders\\Basic_ps.cso", gScratchAllocator);
    ASSERT(vsData.mem && psData.mem);

    const GraphicsPipelineDesc desc{
        .vertexShader = {.type = ShaderType::Vertex,
                         .code = vsData.mem,
                         .codeSize = vsData.size},
        .pixelShader = {.type = ShaderType::Pixel,
                        .code = psData.mem,
                        .codeSize = psData.size},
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
        .sampleDesc = {.Count = 1, .Quality = 0},
        .topology = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE};

    mOpaquePipeline = gGraphicsDevice.CreateGraphicsPipeline(desc);

    GraphicsPipelineDesc transparentDesc = desc;
    transparentDesc.blendDesc = {
        .AlphaToCoverageEnable = TRUE,
        .IndependentBlendEnable = FALSE,
        .RenderTarget = {D3D12_RENDER_TARGET_BLEND_DESC{
            .BlendEnable = TRUE,
            .LogicOpEnable = FALSE,
            .SrcBlend = D3D12_BLEND_SRC_ALPHA,
            .DestBlend = D3D12_BLEND_INV_SRC_ALPHA,
            .BlendOp = D3D12_BLEND_OP_ADD,
            .SrcBlendAlpha = D3D12_BLEND_ONE,
            .DestBlendAlpha = D3D12_BLEND_ZERO,
            .BlendOpAlpha = D3D12_BLEND_OP_ADD,
            .LogicOp = D3D12_LOGIC_OP_NOOP,
            .RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_ALL}}};

    mTransparentPipeline =
        gGraphicsDevice.CreateGraphicsPipeline(transparentDesc);
}

void Renderer::Init()
{
    gGraphicsDevice.Init();

    InitPipelines();

    mStaticConstantBuffer.Init(StaticConstantBufferSize);
    const TextureDesc desc{
        .resourceDesc = {.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D,
                         .Alignment = 0,
                         .Width = gGraphicsDevice.GetDisplayWidth(),
                         .Height = gGraphicsDevice.GetDisplayHeight(),
                         .DepthOrArraySize = 1,
                         .MipLevels = 1,
                         .Format = DXGI_FORMAT_D24_UNORM_S8_UINT,
                         .SampleDesc = {.Count = 1, .Quality = 0},
                         .Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN,
                         .Flags = D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL},
        .viewFlags = TextureView_Dsv};
    mDepthBuffer = gGraphicsDevice.CreateTexture(desc, nullptr);

    const BufferDesc vertexDesc{.size = StaticVertexSize,
                                .stride = sizeof(Vertex),
                                .viewFlags = BufferView_Srv,
                                .access = BufferAccess::GPULocal};
    const BufferDesc indexDesc{.size = StaticIndexSize,
                               .stride = sizeof(uint16_t),
                               .viewFlags = BufferView_None,
                               .access = BufferAccess::GPULocal};

    mVertexBuffer = gGraphicsDevice.CreateBuffer(vertexDesc);
    mIndexBuffer = gGraphicsDevice.CreateBuffer(indexDesc);
}

void Renderer::Shutdown()
{
    gGraphicsDevice.WaitIdle();
    gGraphicsDevice.DestroyPipeline(mOpaquePipeline);
    gGraphicsDevice.DestroyPipeline(mTransparentPipeline);
    mStaticConstantBuffer.Shutdown();
    for (ID3D12CommandAllocator* alloc : mGraphicsContext->cmdAllocators)
    {
        alloc->Release();
    }
    mGraphicsContext->cmdList->Release();
    gGraphicsDevice.DestroyTexture(mDepthBuffer);
    gGraphicsDevice.Shutdown();
}

MaterialHandle Renderer::AllocStaticMaterial(const Material& material)
{
    const ConstantBufferMem mem = mStaticConstantBuffer.Alloc(
        sizeof(Material), D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT);
    std::memcpy(mem.cpuMem, &material, sizeof(Material));
    const usize index = mem.resourceOffset / mem.size;
    return index;
}

void Renderer::BeginFrame(const Scene& scene, const Timer& gameTimer)
{
    gGraphicsDevice.BeginFrame();
    mGraphicsContext->cmdList->Reset(
        mGraphicsContext->cmdAllocators[gGraphicsDevice.GetFrameIndex()],
        nullptr);
    Texture& backbuffer = gGraphicsDevice.GetBackbuffer();

    const D3D12_RESOURCE_BARRIER barrier = DX12::Utils::ResourceBarrier(
        backbuffer.resource, D3D12_RESOURCE_STATE_PRESENT,
        D3D12_RESOURCE_STATE_RENDER_TARGET);

    mGraphicsContext->cmdList->ResourceBarrier(1, &barrier);

    D3D12_VIEWPORT viewport;
    viewport.TopLeftX = 0.0f;
    viewport.TopLeftY = 0.0f;
    viewport.Width = static_cast<float>(gGraphicsDevice.GetDisplayWidth());
    viewport.Height = static_cast<float>(gGraphicsDevice.GetDisplayHeight());
    viewport.MinDepth = 0.0f;
    viewport.MaxDepth = 1.0f;
    mGraphicsContext->cmdList->RSSetViewports(1, &viewport);

    tagRECT scissorRect;
    scissorRect.left = 0;
    scissorRect.top = 0;
    scissorRect.right = gGraphicsDevice.GetDisplayWidth();
    scissorRect.bottom = gGraphicsDevice.GetDisplayHeight();
    mGraphicsContext->cmdList->RSSetScissorRects(1, &scissorRect);

    const Math::Float3 fogColor = scene.GetFog().color;

    const FLOAT clearColor[] = {fogColor.x, fogColor.y, fogColor.z, 1.0f};
    mGraphicsContext->cmdList->ClearRenderTargetView(
        backbuffer.rtvDescriptor.handleCpu, clearColor, 0, nullptr);

    mGraphicsContext->cmdList->ClearDepthStencilView(
        mDepthBuffer->dsvDescriptor.handleCpu, D3D12_CLEAR_FLAG_DEPTH, 1.0f, 0,
        0, nullptr);

    const D3D12_CPU_DESCRIPTOR_HANDLE backBufferView =
        backbuffer.rtvDescriptor.handleCpu;
    const D3D12_CPU_DESCRIPTOR_HANDLE depthStencilView =
        mDepthBuffer->dsvDescriptor.handleCpu;

    mGraphicsContext->cmdList->OMSetRenderTargets(1, &backBufferView, true,
                                                  &depthStencilView);

    mGraphicsContext->cmdList->SetGraphicsRootSignature(
        gGraphicsDevice.mRootSignature);
    mGraphicsContext->cmdList->SetPipelineState(mTransparentPipeline->pipeline);
    mGraphicsContext->cmdList->IASetPrimitiveTopology(
        D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    const D3D12_INDEX_BUFFER_VIEW indexView{
        .BufferLocation = mIndexBuffer->gpuAddress,
        .SizeInBytes = static_cast<UINT>(mIndexBuffer->resourceSize),
        .Format = DXGI_FORMAT_R16_UINT};
    mGraphicsContext->cmdList->IASetIndexBuffer(&indexView);

    const Camera& camera = scene.GetCamera();

    const auto view = camera.GetWorldToView();
    const auto invView = Math::RTInverse(view);
    const auto proj = camera.GetViewToProj();
    const auto invProj = Math::InverseProjection(proj);
    const auto viewProj = camera.GetWorldToProj();
    const auto lights = scene.GetLights();
    const Fog& fog = scene.GetFog();

    FrameConstants constants;
    constants.view = view;
    constants.invView = invView;
    constants.proj = proj;
    constants.invProj = invProj;
    constants.viewProj = viewProj;
    constants.invViewProj = Math::Mult(invProj, invView);
    constants.eyePos = camera.GetPos();
    constants.renderTargetSize = {
        static_cast<float>(gGraphicsDevice.GetDisplayWidth()),
        static_cast<float>(gGraphicsDevice.GetDisplayHeight())};
    constants.invRenderTargetSize =
        {static_cast<float>(1.0f / gGraphicsDevice.GetDisplayWidth()),
         static_cast<float>(1.0f / gGraphicsDevice.GetDisplayHeight())},
    constants.nearPlane = camera.GetNearPlane(),
    constants.farPlane = camera.GetFarPlane(),
    constants.totalTime = gameTimer.GetTotalTime(),
    constants.deltaTime = gameTimer.GetDeltaTime(),
    constants.ambientLight = scene.GetAmbientLight(), constants.lights = {},
    constants.numLights = static_cast<i32>(lights.Size()),
    constants.fogStart = fog.start, constants.fogRange = fog.range,
    constants.fogColor = fog.color;
    std::memcpy(&constants.lights, scene.GetLights().Data(),
                Math::Min(lights.Size(), MaxLights) * sizeof(Light));

    gGraphicsDevice.BindTempConstantBuffer(cmdList, constants, 2);
    mCmdList = cmdList;
} // namespace DX12

void Renderer::Draw(Span<const Renderable> objects)
{
    for (usize i = 0; i < objects.Size(); i++)
    {
        const Renderable& object = objects[i];
        const ObjectConstants objConstants = {
            .world = object.transform, .texTransform = object.texTransform};

        gGraphicsDevice.BindTempConstantBuffer(mCmdList, objConstants, 0);

        mCmdList->SetGraphicsRootConstantBufferView(
            1, gGraphicsDevice.mStaticConstantBuffer.GetGpuBase() +
                   object.material *
                       AlignUp(sizeof(Material),
                               D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT));
        mCmdList->DrawIndexedInstanced(
            static_cast<UINT>(object.geometry.indexCount), 1,
            static_cast<UINT>(object.geometry.indexOffset),
            static_cast<UINT>(object.geometry.vertexOffset), 0);
    }
}

void Renderer::EndFrame()
{
    const D3D12_RESOURCE_BARRIER barrier = Utils::ResourceBarrier(
        gGraphicsDevice.GetBackbuffer(), D3D12_RESOURCE_STATE_RENDER_TARGET,
        D3D12_RESOURCE_STATE_PRESENT);

    mCmdList->ResourceBarrier(1, &barrier);
    gGraphicsDevice.SubmitCommands();
}

void Renderer::Render(const Scene& scene, const Timer& gameTimer)
{
    BeginFrame(scene, gameTimer);

    Draw(scene.GetObjects());
    EndFrame();
}
} // namespace Graphics
