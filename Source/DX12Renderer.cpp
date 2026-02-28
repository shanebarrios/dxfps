#include "DX12Renderer.h"
#include "Scene.h"
#include <d3dcompiler.h>
#include "Texture.h"
#include "Utility.h"
#include "Win32Common.h"
#include "Window.h"
#include "Math.h"
#include "DX12Utils.h"
#include "Timer.h"
#include "Memory.h"
#include "Array.h"

namespace DX12
{

struct ObjectConstants
{
    Math::Mat4 world;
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
    Array<Light, MAX_LIGHTS> lights;
    i32 numLights;
};

static constexpr usize VERTEX_BUFFER_SIZE = 4_MB;
static constexpr usize INDEX_BUFFER_SIZE = 1_MB;
static constexpr usize TEMP_BUFFER_SIZE = 1_MB;
static constexpr usize UPLOAD_BUFFER_SIZE = 512_MB;
static constexpr usize STATIC_CONSTANT_BUFFER_SIZE = 1_MB;
static constexpr u32 RESOURCE_DESCRIPTOR_HEAP_SIZE = 512;

struct FileData
{
    void* mem;
    usize size;
};

static FileData LoadBinary(const char* fname, ArenaAllocator& arena)
{
    const HANDLE file =
        CreateFileA(fname, GENERIC_READ, FILE_SHARE_READ, nullptr,
                    OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return {};

    const DWORD size = GetFileSize(file, nullptr);
    if (size == INVALID_FILE_SIZE)
    {
        CloseHandle(file);
        return {};
    }

    void* mem = arena.Allocate(size);

    DWORD bytesRead;

    if (ReadFile(file, mem, size, &bytesRead, nullptr) == FALSE ||
        bytesRead != size)
    {
        CloseHandle(file);
        return {};
    }

    CloseHandle(file);
    return {.mem = mem, .size = size};
}

void Renderer::InitContext()
{
    UINT debugFlags = 0;
#ifdef _DEBUG
    ID3D12Debug* dc;
    HR_CHECK(D3D12GetDebugInterface(IID_PPV_ARGS(&dc)));
    HR_CHECK(dc->QueryInterface(IID_PPV_ARGS(&mDebugController)));
    mDebugController->EnableDebugLayer();
    mDebugController->SetEnableGPUBasedValidation(TRUE);
    dc->Release();
    debugFlags = DXGI_CREATE_FACTORY_DEBUG;
#endif

    HR_CHECK(CreateDXGIFactory2(debugFlags, IID_PPV_ARGS(&mDxgiFactory)));
    HR_CHECK(D3D12CreateDevice(nullptr, D3D_FEATURE_LEVEL_12_0,
                               IID_PPV_ARGS(&mDevice)));
    HR_CHECK(
        mDevice->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&mFence)));

    D3D12_FEATURE_DATA_MULTISAMPLE_QUALITY_LEVELS msQualityLevels;
    msQualityLevels.Format = BackBufferFormat;
    msQualityLevels.SampleCount = SampleCount;
    msQualityLevels.Flags = D3D12_MULTISAMPLE_QUALITY_LEVELS_FLAG_NONE;
    msQualityLevels.NumQualityLevels = 0;
    HR_CHECK(mDevice->CheckFeatureSupport(
        D3D12_FEATURE_MULTISAMPLE_QUALITY_LEVELS, &msQualityLevels,
        sizeof(msQualityLevels)));
    mMsaaQuality = msQualityLevels.NumQualityLevels;
    ASSERT(mMsaaQuality > 0);
}

void Renderer::InitQueues()
{
    D3D12_COMMAND_QUEUE_DESC queueDesc{};
    queueDesc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
    queueDesc.Flags = D3D12_COMMAND_QUEUE_FLAG_NONE;
    HR_CHECK(mDevice->CreateCommandQueue(&queueDesc, IID_PPV_ARGS(&mCmdQueue)));
    HR_CHECK(mDevice->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT,
                                             IID_PPV_ARGS(&mDirectCmdAlloc)));
    HR_CHECK(mDevice->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT,
                                        mDirectCmdAlloc, nullptr,
                                        IID_PPV_ARGS(&mCmdList)));
    mCmdList->Close();
}

void Renderer::InitDescriptorHeaps()
{
    // 1 view per back buffer
    mRtvHeap.Init(D3D12_DESCRIPTOR_HEAP_TYPE_RTV, SwapchainLength, false);
    // Only 1 depth shader view (resused)
    mDsvHeap.Init(D3D12_DESCRIPTOR_HEAP_TYPE_DSV, 1, false);
    // Tier 1 limit
    mResourceHeap.Init(RESOURCE_DESCRIPTOR_HEAP_SIZE);
}

void Renderer::InitDataBuffers()
{
    const D3D12_RESOURCE_DESC vertexBufferDesc =
        Utils::BufferResourceDesc(VERTEX_BUFFER_SIZE);

    const D3D12_RESOURCE_DESC indexBufferDesc =
        Utils::BufferResourceDesc(INDEX_BUFFER_SIZE);

    const D3D12_HEAP_PROPERTIES vertexBufferHeapProps =
        Utils::HeapProperties(D3D12_HEAP_TYPE_DEFAULT);

    const D3D12_HEAP_PROPERTIES indexBufferHeapProps =
        Utils::HeapProperties(D3D12_HEAP_TYPE_DEFAULT);

    HR_CHECK(mDevice->CreateCommittedResource(
        &indexBufferHeapProps, D3D12_HEAP_FLAG_NONE, &indexBufferDesc,
        D3D12_RESOURCE_STATE_COMMON, nullptr, IID_PPV_ARGS(&mIndexBuffer)));

    HR_CHECK(mDevice->CreateCommittedResource(
        &vertexBufferHeapProps, D3D12_HEAP_FLAG_NONE, &vertexBufferDesc,
        D3D12_RESOURCE_STATE_COMMON, nullptr, IID_PPV_ARGS(&mVertexBuffer)));

    mStaticConstantBuffer.Init(STATIC_CONSTANT_BUFFER_SIZE);
    mUploadBuffer.Init(UPLOAD_BUFFER_SIZE);
}

void Renderer::InitBackbuffers()
{
    for (UINT i = 0; i < SwapchainLength; i++)
    {
        if (mSwapchainBuffers[i])
        {
            mSwapchainBuffers[i]->Release();
            mSwapchainBuffers[i] = nullptr;
        }
        HR_CHECK(mSwapChain->GetBuffer(i, IID_PPV_ARGS(&mSwapchainBuffers[i])));
        mDevice->CreateRenderTargetView(mSwapchainBuffers[i], nullptr,
                                        mRtvHeap.GetHandleCpu(i));
    }
}

void Renderer::InitDepthStencilBuffer()
{
    if (mDepthStencilBuffer)
    {
        mDepthStencilBuffer->Release();
        mDepthStencilBuffer = nullptr;
    }

    const D3D12_RESOURCE_DESC desc = {
        .Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D,
        .Alignment = 0,
        .Width = mRenderWidth,
        .Height = static_cast<UINT>(mRenderHeight),
        .DepthOrArraySize = 1,
        .MipLevels = 1,
        .Format = DepthStencilFormat,
        .SampleDesc = {.Count = 1, .Quality = 0},
        .Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN,
        .Flags = D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL
    };

    const D3D12_CLEAR_VALUE clear = {
        .Format = DepthStencilFormat,
        .DepthStencil = {.Depth = 1.0f, .Stencil = 0}
    };

    const D3D12_HEAP_PROPERTIES heapProps =
        Utils::HeapProperties(D3D12_HEAP_TYPE_DEFAULT);

    HR_CHECK(mDevice->CreateCommittedResource(
        &heapProps, D3D12_HEAP_FLAG_NONE, &desc,
        D3D12_RESOURCE_STATE_DEPTH_WRITE, &clear,
        IID_PPV_ARGS(&mDepthStencilBuffer)));

    mDevice->CreateDepthStencilView(mDepthStencilBuffer, nullptr,
                                    GetDepthStencilView());
}

void Renderer::InitFrameResources()
{
    for (FrameResource& frameResource : mFrameResources)
    {
        HR_CHECK(mDevice->CreateCommandAllocator(
            D3D12_COMMAND_LIST_TYPE_DIRECT,
            IID_PPV_ARGS(&frameResource.cmdAllocator)));
        frameResource.constantBuffer.Init(TEMP_BUFFER_SIZE);
    }
}

void Renderer::InitPipeline()
{
    // Per object
    D3D12_ROOT_PARAMETER rootParam0;
    rootParam0.ParameterType = D3D12_ROOT_PARAMETER_TYPE_CBV;
    rootParam0.Descriptor.ShaderRegister = 0;
    rootParam0.Descriptor.RegisterSpace = 0;
    rootParam0.ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL;

    // Per material
    const D3D12_ROOT_PARAMETER rootParam1 = {
        .ParameterType = D3D12_ROOT_PARAMETER_TYPE_CBV,
        .Descriptor = {.ShaderRegister = 1, .RegisterSpace = 0},
        .ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL,
    };

    // Per scene
    D3D12_DESCRIPTOR_RANGE cbvTable2;
    cbvTable2.RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_CBV;
    cbvTable2.NumDescriptors = 1;
    cbvTable2.BaseShaderRegister = 2;
    cbvTable2.RegisterSpace = 0;
    cbvTable2.OffsetInDescriptorsFromTableStart =
        D3D12_DESCRIPTOR_RANGE_OFFSET_APPEND;

    const D3D12_ROOT_PARAMETER rootParam2 = {
        .ParameterType = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE,
        .DescriptorTable = {.NumDescriptorRanges = 1,
                            .pDescriptorRanges = &cbvTable2},
        .ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL
    };

    const D3D12_ROOT_PARAMETER rootParams[] = {rootParam0, rootParam1,
                                               rootParam2};

    D3D12_ROOT_SIGNATURE_DESC rootSignatureDesc;
    rootSignatureDesc.NumParameters = 3;
    rootSignatureDesc.pParameters = rootParams;
    rootSignatureDesc.NumStaticSamplers = 0;
    rootSignatureDesc.pStaticSamplers = nullptr;
    rootSignatureDesc.Flags =
        D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT;

    ID3DBlob *blob, *errorBlob;

    if (FAILED(D3D12SerializeRootSignature(&rootSignatureDesc,
                                           D3D_ROOT_SIGNATURE_VERSION_1_0,
                                           &blob, &errorBlob)))
    {
        OutputDebugStringA(
            static_cast<const char*>(errorBlob->GetBufferPointer()));
        ExitProcess(1);
    }

    HR_CHECK(mDevice->CreateRootSignature(0, blob->GetBufferPointer(),
                                          blob->GetBufferSize(),
                                          IID_PPV_ARGS(&mRootSignature)));

    blob->Release();

    const ArenaScope scope{gScratchAllocator};

    const FileData vsData =
        LoadBinary("Assets\\Shaders\\Basic_vs.cso", gScratchAllocator);
    const FileData psData =
        LoadBinary("Assets\\Shaders\\Basic_ps.cso", gScratchAllocator);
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
         .AlignedByteOffset = offsetof(Vertex,    pos),
         .InputSlotClass = D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,
         .InstanceDataStepRate = 0},
        {  .SemanticName = "NORMAL",
         .SemanticIndex = 0,
         .Format = DXGI_FORMAT_R32G32B32_FLOAT,
         .InputSlot = 0,
         .AlignedByteOffset = offsetof(Vertex, normal),
         .InputSlotClass = D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,
         .InstanceDataStepRate = 0},
        {      .SemanticName = "UV",
         .SemanticIndex = 0,
         .Format = DXGI_FORMAT_R32G32_FLOAT,
         .InputSlot = 0,
         .AlignedByteOffset = offsetof(Vertex,     uv),
         .InputSlotClass = D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,
         .InstanceDataStepRate = 0}
    };

    D3D12_GRAPHICS_PIPELINE_STATE_DESC pipelineDesc = {};
    pipelineDesc.pRootSignature = mRootSignature;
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
    pipelineDesc.RasterizerState.CullMode = D3D12_CULL_MODE_BACK;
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

    HR_CHECK(mDevice->CreateGraphicsPipelineState(
        &pipelineDesc, IID_PPV_ARGS(&mPipelineState)));

    [[maybe_unused]] Texture* res =
        LoadTextureFromDDS("Assets\\Textures\\wall.dds");
}

void Renderer::Init()
{
    mRenderWidth = gMainWindow.GetClientWidth();
    mRenderHeight = gMainWindow.GetClientHeight();

    mFenceCompleteHandle =
        CreateEventExA(nullptr, nullptr, 0, EVENT_ALL_ACCESS);

    InitContext();

    InitQueues();

    InitSwapchain();

    InitDescriptorHeaps();

    InitDataBuffers();

    InitBackbuffers();

    InitDepthStencilBuffer();

    InitFrameResources();

    InitPipeline();
}

void Renderer::Shutdown()
{
    FlushCommandQueue();
    mUploadBuffer.Flush();

    mCmdList->Release();
    mDirectCmdAlloc->Release();
    for (FrameResource& frameResource : mFrameResources)
    {
        frameResource.cmdAllocator->Release();
        frameResource.constantBuffer.Shutdown();
    }

    mUploadBuffer.Shutdown();
    mStaticConstantBuffer.Shutdown();
    mVertexBuffer->Release();
    mIndexBuffer->Release();
    mDepthStencilBuffer->Release();

    mPipelineState->Release();
    mRootSignature->Release();

    mRtvHeap.Free();
    mDsvHeap.Free();
    mResourceHeap.Shutdown();

    for (ID3D12Resource* buffer : mSwapchainBuffers)
    {
        buffer->Release();
    }

    mCmdQueue->Release();
    mSwapChain->Release();

    mFence->Release();

    mDxgiFactory->Release();

#ifdef _DEBUG
    mDebugController->Release();
    ID3D12DebugDevice* debugDevice;
    if (SUCCEEDED(mDevice->QueryInterface(IID_PPV_ARGS(&debugDevice))))
    {
        debugDevice->ReportLiveDeviceObjects(D3D12_RLDO_DETAIL |
                                             D3D12_RLDO_IGNORE_INTERNAL);
        debugDevice->Release();
    }
#endif

    mDevice->Release();

    CloseHandle(mFenceCompleteHandle);
}

void Renderer::InitSwapchain()
{
    if (mSwapChain)
        mSwapChain->Release();

    UINT flags = 0;
    IDXGIFactory4* factory4 = nullptr;
    if (SUCCEEDED(CreateDXGIFactory1(IID_PPV_ARGS(&factory4))))
    {
        IDXGIFactory5* factory5;
        if (SUCCEEDED(factory4->QueryInterface(IID_PPV_ARGS(&factory5))))
        {
            BOOL allowTearing;
            if (SUCCEEDED(factory5->CheckFeatureSupport(
                    DXGI_FEATURE_PRESENT_ALLOW_TEARING, &allowTearing,
                    sizeof(allowTearing))))
            {
                if (allowTearing)
                    flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING;
            }
            factory5->Release();
        }
    }
    if (factory4)
        factory4->Release();

    // TODO: consider fullscreen swap chain
    DXGI_SWAP_CHAIN_DESC1 desc;
    desc.Width = mRenderWidth;
    desc.Height = mRenderHeight;
    desc.Format = BackBufferFormat;
    desc.Stereo = FALSE;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    desc.BufferCount = SwapchainLength;
    desc.Scaling = DXGI_SCALING_STRETCH;
    desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    desc.AlphaMode = DXGI_ALPHA_MODE_UNSPECIFIED;
    desc.Flags = flags;
    IDXGISwapChain1* swapchain;
    HR_CHECK(mDxgiFactory->CreateSwapChainForHwnd(
        mCmdQueue, reinterpret_cast<HWND>(gMainWindow.GetNativeHandle()), &desc,
        nullptr, nullptr, &swapchain));
    HR_CHECK(swapchain->QueryInterface(IID_PPV_ARGS(&mSwapChain)));
}

void Renderer::ResizeDrawWindow(int width, int height)
{
    if (width == static_cast<int>(mRenderWidth) &&
        height == static_cast<int>(mRenderHeight))
        return;

    mRenderWidth = width;
    mRenderHeight = height;

    FlushCommandQueue();

    InitSwapchain();
    InitBackbuffers();
    InitDepthStencilBuffer();
}

MeshGeometry Renderer::AllocStaticGeometry(const CPUGeometry& geometry)
{
    ASSERT(geometry.vertices.Size() + mVertexBegin < VERTEX_BUFFER_SIZE);
    ASSERT(geometry.indices.Size() + mIndexBegin < INDEX_BUFFER_SIZE);
    const MeshGeometry geom = {.vertexOffset = mVertexBegin / sizeof(Vertex),
                               .vertexCount = geometry.vertices.Size(),
                               .indexOffset = mIndexBegin / sizeof(u16),
                               .indexCount = geometry.indices.Size()};

    const usize vertexSize = geometry.vertices.Size() * sizeof(Vertex);
    const usize indexSize = geometry.indices.Size() * sizeof(u16);

    const UploadContext ctx =
        mUploadBuffer.ResourceUploadBegin(vertexSize + indexSize, 0);
    std::memcpy(ctx.mapped, geometry.vertices.Data(), vertexSize);
    std::memcpy(ctx.mapped + vertexSize, geometry.indices.Data(), indexSize);

    ctx.cmdList->CopyBufferRegion(mVertexBuffer, mVertexBegin, ctx.buffer,
                                  ctx.bufferOffset, vertexSize);
    ctx.cmdList->CopyBufferRegion(mIndexBuffer, mIndexBegin, ctx.buffer,
                                  ctx.bufferOffset + vertexSize, indexSize);

    mUploadBuffer.ResourceUploadSubmit(ctx);

    mVertexBegin += vertexSize;
    mIndexBegin += indexSize;

    return geom;
}

MaterialHandle Renderer::AllocStaticMaterial(const Material& material)
{
    const ConstantBufferMem mem = mStaticConstantBuffer.Alloc(
        sizeof(Material), D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT);
    std::memcpy(mem.cpuMem, &material, sizeof(Material));
    const usize index = mem.resourceOffset / mem.size;
    return index;
}

void Renderer::FinishUploads()
{
    mUploadBuffer.Flush();
}

void Renderer::BeginFrame(const Scene& scene, const Timer& gameTimer)
{
    FrameResource& frameResource = mFrameResources[mFrameIndex];

    if (frameResource.fenceValue != 0 &&
        mFence->GetCompletedValue() < frameResource.fenceValue)
    {
        HR_CHECK(mFence->SetEventOnCompletion(frameResource.fenceValue,
                                              mFenceCompleteHandle));
        WaitForSingleObject(mFenceCompleteHandle, INFINITE);
    }

    HR_CHECK(frameResource.cmdAllocator->Reset());

    HR_CHECK(mCmdList->Reset(frameResource.cmdAllocator, nullptr));

    const ConstantBufferMem mem = frameResource.constantBuffer.Alloc(
        sizeof(FrameConstants), D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT);

    const Camera& camera = scene.GetCamera();

    const auto view = camera.GetWorldToView();
    const auto invView = Math::RTInverse(view);
    const auto proj = camera.GetViewToProj();
    const auto invProj = Math::InverseProjection(proj);
    const auto viewProj = camera.GetWorldToProj();
    const FrameConstants constants = {
        .view = view,
        .invView = invView,
        .proj = proj,
        .invProj = invProj,
        .viewProj = viewProj,
        .invViewProj = Math::Mult(invProj, invView),
        .eyePos = camera.GetPos(),
        .renderTargetSize = {       static_cast<float>(mRenderWidth),
                             static_cast<float>(mRenderHeight)       },
        .invRenderTargetSize = {static_cast<float>(1.0f / mRenderWidth),
                             static_cast<float>(1.0f / mRenderHeight)},
        .nearPlane = camera.GetNearPlane(),
        .farPlane = camera.GetFarPlane(),
        .totalTime = gameTimer.GetTotalTime(),
        .deltaTime = gameTimer.GetDeltaTime(),
        .ambientLight = scene.GetAmbientLight(),
        .lights = scene.GetLights(),
        .numLights = scene.GetLightCount()
    };
    std::memcpy(mem.cpuMem, &constants, sizeof(FrameConstants));
    const D3D12_CONSTANT_BUFFER_VIEW_DESC cbvDesc = {
        .BufferLocation = mem.gpuMem,
        .SizeInBytes =
            AlignUp<u32>(sizeof(FrameConstants),
                         D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT)};
    mFrameDescriptorIndex = mResourceHeap.AllocateDynamicDescriptor();
    mDevice->CreateConstantBufferView(
        &cbvDesc, mResourceHeap.GetCpuHandleForIndex(mFrameDescriptorIndex));

    const D3D12_RESOURCE_BARRIER barrier = Utils::ResourceBarrier(
        mSwapchainBuffers[mSwapchainIndex], D3D12_RESOURCE_STATE_PRESENT,
        D3D12_RESOURCE_STATE_RENDER_TARGET);

    mCmdList->ResourceBarrier(1, &barrier);

    D3D12_VIEWPORT viewport;
    viewport.TopLeftX = 0.0f;
    viewport.TopLeftY = 0.0f;
    viewport.Width = static_cast<float>(mRenderWidth);
    viewport.Height = static_cast<float>(mRenderHeight);
    viewport.MinDepth = 0.0f;
    viewport.MaxDepth = 1.0f;
    mCmdList->RSSetViewports(1, &viewport);

    tagRECT scissorRect;
    scissorRect.left = 0;
    scissorRect.top = 0;
    scissorRect.right = mRenderWidth;
    scissorRect.bottom = mRenderHeight;
    mCmdList->RSSetScissorRects(1, &scissorRect);

    const FLOAT clearColor[] = {0.3f, 0.3f, 0.3f, 1.0f};
    mCmdList->ClearRenderTargetView(GetBackBufferView(), clearColor, 0,
                                    nullptr);
    mCmdList->ClearDepthStencilView(
        GetDepthStencilView(), D3D12_CLEAR_FLAG_DEPTH, 1.0f, 0, 0, nullptr);
}

void Renderer::Draw(const Renderable* objects, usize objectCount)
{
    const D3D12_CPU_DESCRIPTOR_HANDLE backBufferView = GetBackBufferView();
    const D3D12_CPU_DESCRIPTOR_HANDLE depthStencilView = GetDepthStencilView();
    mCmdList->OMSetRenderTargets(1, &backBufferView, true, &depthStencilView);

    ID3D12DescriptorHeap* const heaps[] = {mResourceHeap.GetDescriptorHeap()};
    constexpr usize objConstantSize =
        AlignUp<usize>(sizeof(ObjectConstants),
                       D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT);
    const ConstantBufferMem mem =
        mFrameResources[mFrameIndex].constantBuffer.Alloc(
            objConstantSize * objectCount,
            D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT);

    mCmdList->SetDescriptorHeaps(1, heaps);

    mCmdList->SetPipelineState(mPipelineState);
    mCmdList->SetGraphicsRootSignature(mRootSignature);
    mCmdList->SetGraphicsRootDescriptorTable(
        2, mResourceHeap.GetGpuHandleForIndex(mFrameDescriptorIndex));
    mCmdList->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    D3D12_VERTEX_BUFFER_VIEW bufferView;
    bufferView.BufferLocation = mVertexBuffer->GetGPUVirtualAddress();
    bufferView.SizeInBytes = VERTEX_BUFFER_SIZE;
    bufferView.StrideInBytes = sizeof(Vertex);
    mCmdList->IASetVertexBuffers(0, 1, &bufferView);

    D3D12_INDEX_BUFFER_VIEW indexView;
    indexView.BufferLocation = mIndexBuffer->GetGPUVirtualAddress();
    indexView.SizeInBytes = INDEX_BUFFER_SIZE;
    indexView.Format = DXGI_FORMAT_R16_UINT;
    mCmdList->IASetIndexBuffer(&indexView);

    for (usize i = 0; i < objectCount; i++)
    {
        const Renderable& object = objects[i];
        const ObjectConstants objConstants = {.world = object.transform};
        std::memcpy(mem.cpuMem + i * objConstantSize, &objConstants,
                    sizeof(ObjectConstants));
        mCmdList->SetGraphicsRootConstantBufferView(0, mem.gpuMem +
                                                           i * objConstantSize);
        mCmdList->SetGraphicsRootConstantBufferView(
            1, mStaticConstantBuffer.GetGpuBase() +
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
    FrameResource& frameResource = mFrameResources[mFrameIndex];
    const D3D12_RESOURCE_BARRIER barrier = Utils::ResourceBarrier(
        mSwapchainBuffers[mSwapchainIndex], D3D12_RESOURCE_STATE_RENDER_TARGET,
        D3D12_RESOURCE_STATE_PRESENT);

    mCmdList->ResourceBarrier(1, &barrier);
    mCmdList->Close();

    ID3D12CommandList* commands[] = {mCmdList};
    mCmdQueue->ExecuteCommandLists(1, commands);
    HR_CHECK(mSwapChain->Present(0, 0));

    frameResource.fenceValue = ++mCurrentFence;
    mCmdQueue->Signal(mFence, mCurrentFence);

    mSwapchainIndex = mSwapChain->GetCurrentBackBufferIndex();
    frameResource.constantBuffer.RestoreMarker(0);
    mFrameIndex = (mFrameIndex + 1) % FramesInFlight;
    mUploadBuffer.ClearPending();
}

void Renderer::Render(const Scene& scene, const Timer& gameTimer)
{
    BeginFrame(scene, gameTimer);

    const auto& objects = scene.GetObjects();
    Draw(objects.Data(), objects.Size());
    EndFrame();
} // namespace DX12

D3D12_CPU_DESCRIPTOR_HANDLE Renderer::GetBackBufferView() const
{
    return mRtvHeap.GetHandleCpu(mSwapchainIndex);
}

D3D12_CPU_DESCRIPTOR_HANDLE Renderer::GetDepthStencilView() const
{
    return mDsvHeap.GetHandleCpu(0);
}

void Renderer::FlushCommandQueue()
{
    mCurrentFence++;

    HR_CHECK(mCmdQueue->Signal(mFence, mCurrentFence));

    if (mFence->GetCompletedValue() < mCurrentFence)
    {
        const HANDLE eventHandle =
            CreateEventEx(nullptr, nullptr, 0, EVENT_ALL_ACCESS);

        mFence->SetEventOnCompletion(mCurrentFence, eventHandle);

        WaitForSingleObject(eventHandle, INFINITE);
        CloseHandle(eventHandle);
    }
}
} // namespace DX12
