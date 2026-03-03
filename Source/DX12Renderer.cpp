#include "DX12Renderer.h"
#include "Array.h"
#include "DX12Utils.h"
#include "File.h"
#include "Math.h"
#include "Memory.h"
#include "Scene.h"
#include "Texture.h"
#include "Timer.h"
#include "Utility.h"
#include "Win32Common.h"
#include <cwchar>

namespace DX12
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

static constexpr Array StaticSamplers = {{D3D12_STATIC_SAMPLER_DESC{
    .Filter = D3D12_FILTER_MIN_MAG_MIP_POINT,
    .AddressU = D3D12_TEXTURE_ADDRESS_MODE_WRAP,
    .AddressV = D3D12_TEXTURE_ADDRESS_MODE_WRAP,
    .AddressW = D3D12_TEXTURE_ADDRESS_MODE_WRAP,
    .MipLODBias = 0.0f,
    .MaxAnisotropy = 1,
    .ComparisonFunc = D3D12_COMPARISON_FUNC_ALWAYS,
    .BorderColor = D3D12_STATIC_BORDER_COLOR_OPAQUE_BLACK,
    .MinLOD = 0.0f,
    .MaxLOD = D3D12_FLOAT32_MAX,
    .ShaderRegister = 0,
    .RegisterSpace = 0,
    .ShaderVisibility = D3D12_SHADER_VISIBILITY_PIXEL}}};

void Renderer::InitPipelines()
{
    constexpr usize RootSigParamCount = 3;
    static constexpr Array<D3D12_ROOT_PARAMETER1, RootSigParamCount>
        rootParams = []() {
            Array<D3D12_ROOT_PARAMETER1, RootSigParamCount> arr;
            for (usize i = 0; i < RootSigParamCount; i++)
            {
                arr[i] = D3D12_ROOT_PARAMETER1{
                    .ParameterType = D3D12_ROOT_PARAMETER_TYPE_CBV,
                    .Descriptor = {.ShaderRegister = static_cast<UINT>(i),
                                   .RegisterSpace = 0,
                                   .Flags =
                                       D3D12_ROOT_DESCRIPTOR_FLAG_DATA_STATIC},
                    .ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL,
                };
            }
            return arr;
        }();

    constexpr D3D12_VERSIONED_ROOT_SIGNATURE_DESC rootSignatureDesc = {
        .Version = D3D_ROOT_SIGNATURE_VERSION_1_1,
        .Desc_1_1 = {
            .NumParameters = RootSigParamCount,
            .pParameters = rootParams.Data(),
            .NumStaticSamplers = static_cast<UINT>(StaticSamplers.Size()),
            .pStaticSamplers = StaticSamplers.Data(),
            .Flags =
                D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT |
                D3D12_ROOT_SIGNATURE_FLAG_CBV_SRV_UAV_HEAP_DIRECTLY_INDEXED}};

    ID3DBlob *blob, *errorBlob;

    if (FAILED(D3D12SerializeVersionedRootSignature(&rootSignatureDesc, &blob,
                                                    &errorBlob)))
    {
        OutputDebugStringA(
            static_cast<const char*>(errorBlob->GetBufferPointer()));
        ExitProcess(1);
    }

    HR_CHECK(GetNativeDevice()->CreateRootSignature(
        0, blob->GetBufferPointer(), blob->GetBufferSize(),
        IID_PPV_ARGS(&mDefaultRootSignature)));
    mDefaultRootSignature->SetName(L"DefaultRootSignature");

    blob->Release();

    const ArenaScope scope{gScratchAllocator};

    const FileData vsData = FileSystem::Get().ReadBinaryEntire(
        "Shaders\\Basic_vs.cso", gScratchAllocator);
    const FileData psData = FileSystem::Get().ReadBinaryEntire(
        "Shaders\\Basic_ps.cso", gScratchAllocator);
    ASSERT(vsData.mem && psData.mem);

    const D3D12_SHADER_BYTECODE vsCode = {.pShaderBytecode = vsData.mem,
                                          .BytecodeLength = vsData.size};

    const D3D12_SHADER_BYTECODE psCode = {.pShaderBytecode = psData.mem,
                                          .BytecodeLength = psData.size};

    const D3D12_INPUT_ELEMENT_DESC elementDescs[] = {
        {.SemanticName = "POSITION",
         .SemanticIndex = 0,
         .Format = DXGI_FORMAT_R32G32B32_FLOAT,
         .InputSlot = 0,
         .AlignedByteOffset = offsetof(Vertex, pos),
         .InputSlotClass = D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,
         .InstanceDataStepRate = 0},
        {.SemanticName = "NORMAL",
         .SemanticIndex = 0,
         .Format = DXGI_FORMAT_R32G32B32_FLOAT,
         .InputSlot = 0,
         .AlignedByteOffset = offsetof(Vertex, normal),
         .InputSlotClass = D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,
         .InstanceDataStepRate = 0},
        {.SemanticName = "UV",
         .SemanticIndex = 0,
         .Format = DXGI_FORMAT_R32G32_FLOAT,
         .InputSlot = 0,
         .AlignedByteOffset = offsetof(Vertex, uv),
         .InputSlotClass = D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,
         .InstanceDataStepRate = 0}};

    D3D12_GRAPHICS_PIPELINE_STATE_DESC pipelineDesc = {};
    pipelineDesc.pRootSignature = mDefaultRootSignature;
    pipelineDesc.VS = vsCode;
    pipelineDesc.PS = psCode;
    pipelineDesc.BlendState.AlphaToCoverageEnable = FALSE;
    pipelineDesc.BlendState.IndependentBlendEnable = FALSE;
    pipelineDesc.BlendState.RenderTarget[0].BlendEnable = FALSE;
    pipelineDesc.BlendState.RenderTarget[0].SrcBlend = D3D12_BLEND_ONE;
    pipelineDesc.BlendState.RenderTarget[0].DestBlend = D3D12_BLEND_ZERO;
    pipelineDesc.BlendState.RenderTarget[0].BlendOp = D3D12_BLEND_OP_ADD;
    pipelineDesc.BlendState.RenderTarget[0].SrcBlendAlpha = D3D12_BLEND_ONE;
    pipelineDesc.BlendState.RenderTarget[0].DestBlendAlpha = D3D12_BLEND_ZERO;
    pipelineDesc.BlendState.RenderTarget[0].BlendOpAlpha = D3D12_BLEND_OP_ADD;
    pipelineDesc.BlendState.RenderTarget[0].LogicOp = D3D12_LOGIC_OP_NOOP;
    pipelineDesc.BlendState.RenderTarget[0].RenderTargetWriteMask =
        D3D12_COLOR_WRITE_ENABLE_ALL;
    pipelineDesc.SampleMask = UINT_MAX;
    pipelineDesc.RasterizerState.FillMode = D3D12_FILL_MODE_SOLID;
    pipelineDesc.RasterizerState.CullMode = D3D12_CULL_MODE_NONE;
    pipelineDesc.RasterizerState.FrontCounterClockwise = FALSE;
    pipelineDesc.RasterizerState.DepthBias = 0;
    pipelineDesc.RasterizerState.DepthBiasClamp = 0.0f;
    pipelineDesc.RasterizerState.SlopeScaledDepthBias = 0.0f;
    pipelineDesc.RasterizerState.DepthClipEnable = TRUE;
    pipelineDesc.RasterizerState.MultisampleEnable = FALSE;
    pipelineDesc.RasterizerState.AntialiasedLineEnable = FALSE;
    pipelineDesc.RasterizerState.ForcedSampleCount = 0;
    pipelineDesc.RasterizerState.ConservativeRaster =
        D3D12_CONSERVATIVE_RASTERIZATION_MODE_OFF;
    pipelineDesc.DepthStencilState.DepthEnable = TRUE;
    pipelineDesc.DepthStencilState.DepthWriteMask = D3D12_DEPTH_WRITE_MASK_ALL;
    pipelineDesc.DepthStencilState.DepthFunc = D3D12_COMPARISON_FUNC_LESS;
    pipelineDesc.DepthStencilState.StencilEnable = FALSE;
    pipelineDesc.DepthStencilState.StencilReadMask =
        D3D12_DEFAULT_STENCIL_READ_MASK;
    pipelineDesc.DepthStencilState.StencilWriteMask =
        D3D12_DEFAULT_STENCIL_WRITE_MASK;
    pipelineDesc.DepthStencilState.FrontFace.StencilFailOp =
        D3D12_STENCIL_OP_KEEP;
    pipelineDesc.DepthStencilState.FrontFace.StencilDepthFailOp =
        D3D12_STENCIL_OP_KEEP;
    pipelineDesc.DepthStencilState.FrontFace.StencilPassOp =
        D3D12_STENCIL_OP_KEEP;
    pipelineDesc.DepthStencilState.FrontFace.StencilFunc =
        D3D12_COMPARISON_FUNC_ALWAYS;
    pipelineDesc.DepthStencilState.BackFace.StencilFailOp =
        D3D12_STENCIL_OP_KEEP;
    pipelineDesc.DepthStencilState.BackFace.StencilDepthFailOp =
        D3D12_STENCIL_OP_KEEP;
    pipelineDesc.DepthStencilState.BackFace.StencilPassOp =
        D3D12_STENCIL_OP_KEEP;
    pipelineDesc.DepthStencilState.BackFace.StencilFunc =
        D3D12_COMPARISON_FUNC_ALWAYS;
    pipelineDesc.InputLayout.NumElements =
        sizeof(elementDescs) / sizeof(D3D12_INPUT_ELEMENT_DESC);
    pipelineDesc.InputLayout.pInputElementDescs = elementDescs;
    pipelineDesc.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
    pipelineDesc.NumRenderTargets = 1;
    pipelineDesc.RTVFormats[0] = BackBufferFormat;
    pipelineDesc.DSVFormat = DepthStencilFormat;
    pipelineDesc.SampleDesc.Count = 1;
    pipelineDesc.SampleDesc.Quality = 0;

    mOpaquePipelineState = gGraphicsDevice.CreatePipeline(pipelineDesc);

    D3D12_GRAPHICS_PIPELINE_STATE_DESC transparentDesc = pipelineDesc;
    transparentDesc.BlendState = {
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

    mTransparentPipelineState = gGraphicsDevice.CreatePipeline(transparentDesc);
}

void Renderer::Init()
{
    gGraphicsDevice.Init();

    InitPipelines();
}

void Renderer::Shutdown()
{
    gGraphicsDevice.FlushCommandQueue();
    mOpaquePipelineState.pipeline->Release();
    mTransparentPipelineState.pipeline->Release();
    mDefaultRootSignature->Release();
    gGraphicsDevice.Shutdown();
}

MaterialHandle Renderer::AllocStaticMaterial(const Material& material)
{
    const ConstantBufferMem mem = gGraphicsDevice.mStaticConstantBuffer.Alloc(
        sizeof(Material), D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT);
    std::memcpy(mem.cpuMem, &material, sizeof(Material));
    const usize index = mem.resourceOffset / mem.size;
    return index;
}

void Renderer::BeginFrame(const Scene& scene, const Timer& gameTimer)
{
    gGraphicsDevice.WaitForPreviousFrame();
    ID3D12GraphicsCommandList* cmdList = gGraphicsDevice.BeginCommandList();
    const D3D12_RESOURCE_BARRIER barrier = Utils::ResourceBarrier(
        gGraphicsDevice.GetBackbuffer(), D3D12_RESOURCE_STATE_PRESENT,
        D3D12_RESOURCE_STATE_RENDER_TARGET);

    cmdList->ResourceBarrier(1, &barrier);

    D3D12_VIEWPORT viewport;
    viewport.TopLeftX = 0.0f;
    viewport.TopLeftY = 0.0f;
    viewport.Width = static_cast<float>(gGraphicsDevice.GetDisplayWidth());
    viewport.Height = static_cast<float>(gGraphicsDevice.GetDisplayHeight());
    viewport.MinDepth = 0.0f;
    viewport.MaxDepth = 1.0f;
    cmdList->RSSetViewports(1, &viewport);

    tagRECT scissorRect;
    scissorRect.left = 0;
    scissorRect.top = 0;
    scissorRect.right = gGraphicsDevice.GetDisplayWidth();
    scissorRect.bottom = gGraphicsDevice.GetDisplayHeight();
    cmdList->RSSetScissorRects(1, &scissorRect);

    const Math::Float3 fogColor = scene.GetFog().color;

    gGraphicsDevice.ClearBackBuffer(cmdList,
                                    {fogColor.x, fogColor.y, fogColor.z, 1.0f});
    gGraphicsDevice.ClearDepthBuffer(cmdList);

    const D3D12_CPU_DESCRIPTOR_HANDLE backBufferView =
        gGraphicsDevice.GetBackBufferView();
    const D3D12_CPU_DESCRIPTOR_HANDLE depthStencilView =
        gGraphicsDevice.GetDepthStencilView();

    cmdList->OMSetRenderTargets(1, &backBufferView, true, &depthStencilView);

    gGraphicsDevice.BindPipeline(mTransparentPipelineState, cmdList);
    cmdList->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    gGraphicsDevice.BindDefaultVertexIndexBuffers(cmdList);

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
} // namespace DX12
