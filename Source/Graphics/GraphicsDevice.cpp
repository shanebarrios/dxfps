#include "Graphics/GraphicsDevice.h"
#include "Core/Memory.h"
#include "Core/Window.h"
#include "Graphics/DX12Utils.h"
#include "Graphics/RenderCommon.h"
#include "Lib/D3D12MemAlloc.h"
#include "Platform/Win32/Win32Common.h"
#include "imgui.h"
#include "imgui_impl_dx12.h"
#include "imgui_impl_win32.h"
#include <cwchar>

namespace Graphics
{
void Device::Init()
{
    mDisplayWidth = gMainWindow.GetClientWidth();
    mDisplayHeight = gMainWindow.GetClientHeight();

    InitContext();

    InitQueues();

    InitSwapchain();

    InitDescriptorHeaps();

    InitDataBuffers();

    InitBackbuffers();

    InitRootSignature();
}

void Device::BeginFrame()
{
    if (mFrameEndFences[mSwapchainIndex].graphics != 0 &&
        mGraphicsQueue.fence->GetCompletedValue() <
            mFrameEndFences[mSwapchainIndex].graphics)
    {
        HR_CHECK(mGraphicsQueue.fence->SetEventOnCompletion(
            mFrameEndFences[mSwapchainIndex].graphics,
            mGraphicsQueue.fenceEventHandle));
        WaitForSingleObject(mGraphicsQueue.fenceEventHandle, INFINITE);
    }
    if (mFrameEndFences[mSwapchainIndex].compute != 0 &&
        mComputeQueue.fence->GetCompletedValue() <
            mFrameEndFences[mSwapchainIndex].compute)
    {
        HR_CHECK(mComputeQueue.fence->SetEventOnCompletion(
            mFrameEndFences[mSwapchainIndex].compute,
            mComputeQueue.fenceEventHandle));
        WaitForSingleObject(mComputeQueue.fenceEventHandle, INFINITE);
    }
}

void Device::EndFrame() {}

void Device::Present()
{
    HR_CHECK(mSwapChain->Present(
        0, mTearingSupported ? DXGI_PRESENT_ALLOW_TEARING : 0));
    mFrameEndFences[mSwapchainIndex].graphics = ++mGraphicsQueue.fenceValue;
    mGraphicsQueue.queue->Signal(mGraphicsQueue.fence,
                                 mGraphicsQueue.fenceValue);
    mFrameEndFences[mSwapchainIndex].compute = ++mComputeQueue.fenceValue;
    mComputeQueue.queue->Signal(mComputeQueue.fence, mComputeQueue.fenceValue);
    mUploadBuffer.ClearPending();

    mFrameIndex = (mFrameIndex + 1) % FramesInFlight;
    mSwapchainIndex = (mSwapchainIndex + 1) % SwapchainLength;
}

void Device::InitContext()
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

    IDXGIAdapter1* adapter1 = nullptr;
    IDXGIAdapter4* adapter4 = nullptr;
    usize maxVideoMemory = 0;

    for (UINT i = 0;
         mDxgiFactory->EnumAdapters1(i, &adapter1) != DXGI_ERROR_NOT_FOUND; i++)
    {
        DXGI_ADAPTER_DESC1 desc;
        adapter1->GetDesc1(&desc);

        ID3D12Device* device = nullptr;
        if (!(desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) &&
            desc.DedicatedVideoMemory > maxVideoMemory &&
            SUCCEEDED(D3D12CreateDevice(adapter1, D3D_FEATURE_LEVEL_12_0,
                                        IID_PPV_ARGS(&device))))
        {
            maxVideoMemory = desc.DedicatedVideoMemory;
            if (adapter4)
                adapter4->Release();
            if (mDevice)
                mDevice->Release();
            mDevice = device;
            HR_CHECK(adapter1->QueryInterface(IID_PPV_ARGS(&adapter4)));
        }
        adapter1->Release();
    }

    mAdapter = adapter4;
    mDevice->SetName(L"MainDevice");

    const D3D12MA::ALLOCATOR_DESC allocatorDesc{
        .Flags = D3D12MA_RECOMMENDED_ALLOCATOR_FLAGS,
        .pDevice = mDevice,
        .PreferredBlockSize = 0,
        .pAllocationCallbacks = nullptr,
        .pAdapter = adapter4};

    HR_CHECK(D3D12MA::CreateAllocator(&allocatorDesc, &mAllocator));
}

void Queue::Init(QueueType type_)
{
    ID3D12Device* device = GetNativeDevice();
    D3D12_COMMAND_LIST_TYPE nativeType;
    switch (type_)
    {
    case QueueType::Graphics:
        nativeType = D3D12_COMMAND_LIST_TYPE_DIRECT;
        break;
    case QueueType::Compute:
        nativeType = D3D12_COMMAND_LIST_TYPE_COMPUTE;
        break;
    default: __assume(false);
    }

    const D3D12_COMMAND_QUEUE_DESC desc{.Type = nativeType,
                                        .Priority = 0,
                                        .Flags = D3D12_COMMAND_QUEUE_FLAG_NONE,
                                        .NodeMask = 0};
    HR_CHECK(device->CreateCommandQueue(&desc, IID_PPV_ARGS(&queue)));
    HR_CHECK(
        device->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&fence)));
    fenceEventHandle = CreateEventEx(nullptr, nullptr, 0, EVENT_ALL_ACCESS);
    fenceValue = 0;
    type = type_;
}

void Queue::Shutdown()
{
    fence->Release();
    queue->Release();
    CloseHandle(fenceEventHandle);
}

void Queue::WaitForFenceCPU(u64 value)
{
    if (fence->GetCompletedValue() < value)
    {
        fence->SetEventOnCompletion(value, fenceEventHandle);
        WaitForSingleObject(fenceEventHandle, INFINITE);
    }
}

void Queue::WaitIdle()
{
    WaitForFenceCPU(fenceValue);
}

void Device::InitQueues()
{
    mGraphicsQueue.Init(QueueType::Graphics);
    mComputeQueue.Init(QueueType::Compute);
}

void Device::InitSwapchain()
{
    if (mSwapChain)
    {
        UINT flags = 0;
        if (mTearingSupported)
            flags |= DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING;
        HR_CHECK(mSwapChain->ResizeBuffers(SwapchainLength, mDisplayWidth,
                                           mDisplayHeight,
                                           DX12::SwapchainFormat, flags));
        return;
    }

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
                {
                    flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING;
                    mTearingSupported = true;
                }
            }
            factory5->Release();
        }
    }
    if (factory4)
        factory4->Release();

    // TODO: consider fullscreen swap chain
    DXGI_SWAP_CHAIN_DESC1 desc;
    desc.Width = mDisplayWidth;
    desc.Height = mDisplayHeight;
    desc.Format = DX12::SwapchainFormat;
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
        mGraphicsQueue.queue,
        reinterpret_cast<HWND>(gMainWindow.GetNativeHandle()), &desc, nullptr,
        nullptr, &swapchain));
    HR_CHECK(swapchain->QueryInterface(IID_PPV_ARGS(&mSwapChain)));
    swapchain->Release();
}

void Device::InitDescriptorHeaps()
{
    mRtvStagingHeap.Init(mDevice, D3D12_DESCRIPTOR_HEAP_TYPE_RTV, 1024);
    // Only 1 depth shader view (reused)
    mDsvStagingHeap.Init(mDevice, D3D12_DESCRIPTOR_HEAP_TYPE_DSV, 1024);
    mSrvStagingHeap.Init(mDevice, D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV,
                         ResourceDescriptorHeapSize);
    mPassDescriptorHeap.Init(mDevice, D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV,
                             1024, 4096);
}

void Device::InitDataBuffers()
{
    mUploadBuffer.Init(UploadBufferSize, L"UploadBuffer");
}

void Device::InitBackbuffers()
{
    for (UINT i = 0; i < SwapchainLength; i++)
    {
        if (mSwapchainBuffers[i].resource)
        {
            mSwapchainBuffers[i].resource->Release();
            mSwapchainBuffers[i].resource = nullptr;
        }

        mSwapchainBuffers[i].type = GPUResourceType::Texture;
        mSwapchainBuffers[i].desc = {};
        mSwapchainBuffers[i].gpuAddress = 0;
        mSwapchainBuffers[i].state = D3D12_RESOURCE_STATE_PRESENT;
        mSwapchainBuffers[i].resourceOffset = 0;
        mSwapchainBuffers[i].resourceSize = 0;

        HR_CHECK(mSwapChain->GetBuffer(
            i, IID_PPV_ARGS(&mSwapchainBuffers[i].resource)));

        wchar_t str[256];
        swprintf_s(str, L"SwapchainBuffer%d", i);
        mSwapchainBuffers[i].resource->SetName(str);

        const Descriptor rtv = mRtvStagingHeap.AllocDescriptor();
        const D3D12_RENDER_TARGET_VIEW_DESC viewDesc{
            .Format = DX12::BackBufferFormat,
            .ViewDimension = D3D12_RTV_DIMENSION_TEXTURE2D,
            .Texture2D = {.MipSlice = 0, .PlaneSlice = 0}};
        mDevice->CreateRenderTargetView(mSwapchainBuffers[i].resource,
                                        &viewDesc, rtv.handleCpu);
        mSwapchainBuffers[i].rtvDescriptor = rtv;
        mSwapchainBuffers[i].dsvDescriptor = {};
        mSwapchainBuffers[i].srvDescriptor = {};
        mSwapchainBuffers[i].uavDescriptor = {};
    }
}

void Device::InitRootSignature()
{
    constexpr usize RootSigParamCount = 3;

    static constexpr Array StaticSamplers = {
        {D3D12_STATIC_SAMPLER_DESC1{.Filter = D3D12_FILTER_MIN_MAG_MIP_POINT,
                                    .AddressU = D3D12_TEXTURE_ADDRESS_MODE_WRAP,
                                    .AddressV = D3D12_TEXTURE_ADDRESS_MODE_WRAP,
                                    .AddressW = D3D12_TEXTURE_ADDRESS_MODE_WRAP,
                                    .MinLOD = 0.0f,
                                    .MaxLOD = D3D12_FLOAT32_MAX,
                                    .ShaderRegister = 0,
                                    .ShaderVisibility =
                                        D3D12_SHADER_VISIBILITY_ALL},
         {.Filter = D3D12_FILTER_ANISOTROPIC,
          .AddressU = D3D12_TEXTURE_ADDRESS_MODE_WRAP,
          .AddressV = D3D12_TEXTURE_ADDRESS_MODE_WRAP,
          .AddressW = D3D12_TEXTURE_ADDRESS_MODE_WRAP,
          .MaxAnisotropy = 8,
          .MinLOD = 0.0f,
          .MaxLOD = D3D12_FLOAT32_MAX,
          .ShaderRegister = 1,
          .ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL},
         {.Filter = D3D12_FILTER_MIN_MAG_MIP_LINEAR,
          .AddressU = D3D12_TEXTURE_ADDRESS_MODE_CLAMP,
          .AddressV = D3D12_TEXTURE_ADDRESS_MODE_CLAMP,
          .AddressW = D3D12_TEXTURE_ADDRESS_MODE_CLAMP,
          .MinLOD = 0.0f,
          .MaxLOD = D3D12_FLOAT32_MAX,
          .ShaderRegister = 2,
          .ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL},
         {.Filter = D3D12_FILTER_MIN_MAG_MIP_POINT,
          .AddressU = D3D12_TEXTURE_ADDRESS_MODE_CLAMP,
          .AddressV = D3D12_TEXTURE_ADDRESS_MODE_CLAMP,
          .AddressW = D3D12_TEXTURE_ADDRESS_MODE_CLAMP,
          .MinLOD = 0.0f,
          .MaxLOD = D3D12_FLOAT32_MAX,
          .ShaderRegister = 3,
          .ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL},
         {.Filter = D3D12_FILTER_MIN_MAG_MIP_LINEAR,
          .AddressU = D3D12_TEXTURE_ADDRESS_MODE_WRAP,
          .AddressV = D3D12_TEXTURE_ADDRESS_MODE_WRAP,
          .AddressW = D3D12_TEXTURE_ADDRESS_MODE_WRAP,
          .MinLOD = 0.0f,
          .MaxLOD = D3D12_FLOAT32_MAX,
          .ShaderRegister = 4,
          .ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL},
         {.Filter = D3D12_FILTER_COMPARISON_MIN_MAG_MIP_LINEAR,
          .AddressU = D3D12_TEXTURE_ADDRESS_MODE_CLAMP,
          .AddressV = D3D12_TEXTURE_ADDRESS_MODE_CLAMP,
          .AddressW = D3D12_TEXTURE_ADDRESS_MODE_CLAMP,
          .ComparisonFunc = D3D12_COMPARISON_FUNC_LESS_EQUAL,
          .MinLOD = 0.0f,
          .MaxLOD = D3D12_FLOAT32_MAX,
          .ShaderRegister = 5,
          .ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL}}};

    static constexpr Array<D3D12_ROOT_PARAMETER1, RootSigParamCount>
        rootParams = []() {
            Array<D3D12_ROOT_PARAMETER1, RootSigParamCount> arr;
            arr[0] = D3D12_ROOT_PARAMETER1{
                .ParameterType = D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS,
                .Constants = {.ShaderRegister = 0,
                              .RegisterSpace = 0,
                              .Num32BitValues = 32},
                .ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL};

            for (usize i = 1; i < RootSigParamCount; i++)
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
        .Version = D3D_ROOT_SIGNATURE_VERSION_1_2,
        .Desc_1_2 = {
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

    HR_CHECK(mDevice->CreateRootSignature(0, blob->GetBufferPointer(),
                                          blob->GetBufferSize(),
                                          IID_PPV_ARGS(&mRootSignature)));
    mRootSignature->SetName(L"MainRootSignature");
    blob->Release();
}

void Device::Shutdown()
{
    WaitIdle();

    mUploadBuffer.Shutdown();

    mRtvStagingHeap.Free();
    mDsvStagingHeap.Free();
    mSrvStagingHeap.Free();
    mPassDescriptorHeap.Free();

    for (Texture& tex : mSwapchainBuffers)
    {
        tex.resource->Release();
        tex = {};
    }

    mRootSignature->Release();

    mGraphicsQueue.Shutdown();
    mComputeQueue.Shutdown();

    mAllocator->Release();

    mSwapChain->Release();

#ifdef _DEBUG
    mDebugController->Release();
    ID3D12DebugDevice* debugDevice = nullptr;
    mDevice->QueryInterface(IID_PPV_ARGS(&debugDevice));
#endif

    mAdapter->Release();
    mDxgiFactory->Release();
    mDevice->Release();

#ifdef _DEBUG
    if (debugDevice)
    {
        debugDevice->ReportLiveDeviceObjects(D3D12_RLDO_DETAIL |
                                             D3D12_RLDO_IGNORE_INTERNAL);
        debugDevice->Release();
    }
#endif
}

void Device::WaitIdle()
{
    mGraphicsQueue.WaitIdle();
    mComputeQueue.WaitIdle();
    mUploadBuffer.Flush();
}

void Device::ResizeDrawWindow(int width, int height)
{
    if (width == static_cast<int>(mDisplayWidth) &&
        height == static_cast<int>(mDisplayHeight))
        return;

    mDisplayWidth = width;
    mDisplayHeight = height;

    WaitIdle();

    for (Texture& tex : mSwapchainBuffers)
    {
        tex.resource->Release();
        tex.resource = nullptr;
        mRtvStagingHeap.FreeDescriptor(tex.rtvDescriptor);
    }

    InitSwapchain();
    InitBackbuffers();

    mSwapchainIndex = mSwapChain->GetCurrentBackBufferIndex();
}

bool Device::CreateGraphicsPipeline(const GraphicsPipelineDesc& desc,
                                    Pipeline& pipeline)
{
    auto toNativeShader = [](const Shader& shader) -> D3D12_SHADER_BYTECODE {
        return {.pShaderBytecode = shader.code,
                .BytecodeLength = shader.codeSize};
    };

    D3D12_GRAPHICS_PIPELINE_STATE_DESC pipelineDesc{
        .pRootSignature = mRootSignature,
        .VS = toNativeShader(desc.vertexShader),
        .PS = toNativeShader(desc.pixelShader),
        .DS = toNativeShader(desc.domainShader),
        .HS = toNativeShader(desc.hullShader),
        .GS = toNativeShader(desc.geomShader),
        .StreamOutput = {},
        .BlendState = desc.blendDesc,
        .SampleMask = UINT_MAX,
        .RasterizerState = desc.rasterizerDesc,
        .DepthStencilState = desc.depthStencilDesc,
        .InputLayout = {},
        .IBStripCutValue = D3D12_INDEX_BUFFER_STRIP_CUT_VALUE_DISABLED,
        .PrimitiveTopologyType = desc.topology,
        .NumRenderTargets = desc.numRenderTargets,
        .RTVFormats = {},
        .DSVFormat = desc.depthStencilFormat,
        .SampleDesc = desc.sampleDesc,
        .NodeMask = 0,
        .CachedPSO = {},
        .Flags = D3D12_PIPELINE_STATE_FLAG_NONE};
    for (size_t i = 0; i < desc.numRenderTargets; i++)
    {
        pipelineDesc.RTVFormats[i] = desc.renderTargetFormats[i];
    }

    HR_CHECK(mDevice->CreateGraphicsPipelineState(
        &pipelineDesc, IID_PPV_ARGS(&pipeline.pipeline)));
    pipeline.rootSignature = mRootSignature;
    pipeline.type = PipelineType::Graphics;

    return true;
}

bool Device::CreateComputePipeline(const ComputePipelineDesc& desc,
                                   Pipeline& pipeline)
{
    const D3D12_COMPUTE_PIPELINE_STATE_DESC pipelineDesc{
        .pRootSignature = mRootSignature,
        .CS = {.pShaderBytecode = desc.computeShader.code,
               .BytecodeLength = desc.computeShader.codeSize},
        .NodeMask = 0,
        .CachedPSO = {},
        .Flags = D3D12_PIPELINE_STATE_FLAG_NONE};

    HR_CHECK(mDevice->CreateComputePipelineState(
        &pipelineDesc, IID_PPV_ARGS(&pipeline.pipeline)));
    pipeline.rootSignature = mRootSignature;
    pipeline.type = PipelineType::Compute;

    return true;
}

bool Device::CreateGraphicsContext(GraphicsContext& ctx)
{
    for (ID3D12CommandAllocator*& cmdAlloc : ctx.cmdAllocators)
    {
        HR_CHECK(mDevice->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT,
                                                 IID_PPV_ARGS(&cmdAlloc)));
    }
    HR_CHECK(mDevice->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT,
                                        ctx.cmdAllocators[mFrameIndex], nullptr,
                                        IID_PPV_ARGS(&ctx.cmdList)));
    ctx.cmdList->Close();
    ctx.type = ContextType::Graphics;
    return true;
}

bool Device::CreateComputeContext(ComputeContext& ctx)
{
    for (ID3D12CommandAllocator*& cmdAlloc : ctx.cmdAllocators)
    {
        HR_CHECK(mDevice->CreateCommandAllocator(
            D3D12_COMMAND_LIST_TYPE_COMPUTE, IID_PPV_ARGS(&cmdAlloc)));
    }
    HR_CHECK(mDevice->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_COMPUTE,
                                        ctx.cmdAllocators[mFrameIndex], nullptr,
                                        IID_PPV_ARGS(&ctx.cmdList)));
    ctx.cmdList->Close();
    ctx.type = ContextType::Compute;
    return true;
}

static DXGI_FORMAT DepthToSrvFormat(DXGI_FORMAT format)
{
    switch (format)
    {
    case DXGI_FORMAT_R32_TYPELESS:
    case DXGI_FORMAT_D32_FLOAT: return DXGI_FORMAT_R32_FLOAT;
    case DXGI_FORMAT_D16_UNORM: return DXGI_FORMAT_R16_UNORM;
    case DXGI_FORMAT_D24_UNORM_S8_UINT:
    case DXGI_FORMAT_R24G8_TYPELESS: return DXGI_FORMAT_R24_UNORM_X8_TYPELESS;
    case DXGI_FORMAT_D32_FLOAT_S8X24_UINT:
        return DXGI_FORMAT_R32_FLOAT_X8X24_TYPELESS;
    default: return DXGI_FORMAT_UNKNOWN;
    }
}

static DXGI_FORMAT DepthToDsvFormat(DXGI_FORMAT format)
{
    switch (format)
    {
    case DXGI_FORMAT_R32_TYPELESS: return DXGI_FORMAT_D32_FLOAT;
    case DXGI_FORMAT_R16_TYPELESS: return DXGI_FORMAT_D16_UNORM;
    case DXGI_FORMAT_R24G8_TYPELESS: return DXGI_FORMAT_D24_UNORM_S8_UINT;
    case DXGI_FORMAT_R32G8X24_TYPELESS: return DXGI_FORMAT_D32_FLOAT_S8X24_UINT;
    default: return format;
    }
}

bool Device::CreateTexture(const TextureDesc& desc, const void* data,
                           Texture& texture)
{
    D3D12_CLEAR_VALUE clearValue;
    D3D12_RESOURCE_STATES initState = D3D12_RESOURCE_STATE_COMMON;
    const D3D12_CLEAR_VALUE* pClearValue = nullptr;

    if (desc.optimizedClear)
    {
        clearValue.Format = desc.optimizedClear->format;
        if (desc.optimizedClear->type == ClearValue::DepthStencil)
        {
            clearValue.DepthStencil.Depth =
                desc.optimizedClear->depthStencil.depth;
            clearValue.DepthStencil.Stencil =
                static_cast<UINT8>(desc.optimizedClear->depthStencil.stencil);
        }
        else
        {
            const Float4& value = desc.optimizedClear->color.value;
            clearValue.Color[0] = value.x;
            clearValue.Color[1] = value.y;
            clearValue.Color[2] = value.z;
            clearValue.Color[3] = value.w;
        }
        pClearValue = &clearValue;
    }

    if (desc.viewFlags & TextureView_Dsv)
    {
        initState = D3D12_RESOURCE_STATE_DEPTH_WRITE;
    }

    const D3D12MA::ALLOCATION_DESC allocDesc{
        .Flags = D3D12MA::ALLOCATION_FLAG_NONE,
        .HeapType = D3D12_HEAP_TYPE_DEFAULT,
        .ExtraHeapFlags = D3D12_HEAP_FLAG_NONE,
        .CustomPool = nullptr,
        .pPrivateData = nullptr};

    ID3D12Resource* resource;
    D3D12MA::Allocation* alloc;

    HR_CHECK(mAllocator->CreateResource(&allocDesc, &desc.resourceDesc,
                                        initState, pClearValue, &alloc,
                                        IID_PPV_ARGS(&resource)));

    const usize numResources =
        desc.resourceDesc.DepthOrArraySize * desc.resourceDesc.MipLevels;

    UINT64 totalBytes;
    mDevice->GetCopyableFootprints(&desc.resourceDesc, 0,
                                   static_cast<UINT>(numResources), 0, nullptr,
                                   nullptr, nullptr, &totalBytes);

    if (data)
    {
        ArenaScope arenaScope{gMemorySystem.GetScratch()};
        auto* footprints =
            arenaScope.AllocateArr<D3D12_PLACED_SUBRESOURCE_FOOTPRINT>(
                numResources);
        auto* rowSizes = arenaScope.AllocateArr<UINT64>(numResources);
        auto* numRows = arenaScope.AllocateArr<UINT>(numResources);

        const UploadContext uploadCtx = mUploadBuffer.ResourceUploadBegin(
            totalBytes, D3D12_TEXTURE_DATA_PLACEMENT_ALIGNMENT);

        mDevice->GetCopyableFootprints(
            &desc.resourceDesc, 0, static_cast<UINT>(numResources),
            uploadCtx.bufferOffset, footprints, numRows, rowSizes, nullptr);

        const u8* texData = static_cast<const u8*>(data);
        for (usize i = 0; i < numResources; i++)
        {
            u8* dst = uploadCtx.mapped +
                      (footprints[i].Offset - uploadCtx.bufferOffset);
            for (usize row = 0; row < numRows[i]; row++)
            {
                memcpy(dst + row * footprints[i].Footprint.RowPitch, texData,
                       rowSizes[i]);
                texData += rowSizes[i];
            }
            const D3D12_TEXTURE_COPY_LOCATION dstRegion = {
                .pResource = resource,
                .Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX,
                .SubresourceIndex = static_cast<UINT>(i)};

            const D3D12_TEXTURE_COPY_LOCATION srcRegion = {
                .pResource = uploadCtx.buffer,
                .Type = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT,
                .PlacedFootprint = footprints[i]};

            uploadCtx.cmdList->CopyTextureRegion(&dstRegion, 0, 0, 0,
                                                 &srcRegion, nullptr);
        }
        mUploadBuffer.ResourceUploadSubmit(uploadCtx);
    }

    texture.type = GPUResourceType::Texture;
    texture.state = initState;
    texture.desc = desc.resourceDesc;
    texture.gpuAddress = 0;
    texture.resource = resource;
    texture.allocation = alloc;
    texture.resourceOffset = 0;
    texture.resourceSize = texture.resourceSize =
        totalBytes; // TODO: Is this accurate?
    texture.srvDescriptor.index = texture.dsvDescriptor.index =
        texture.uavDescriptor.index = texture.rtvDescriptor.index =
            static_cast<DescriptorIndex>(-1);

    const bool32 multiSample = texture.desc.SampleDesc.Count > 1;

    if (desc.viewFlags & TextureView_Srv)
    {
        // TODO: Don't hardcode view dimension
        const DXGI_FORMAT fmt = (desc.viewFlags & TextureView_Dsv)
                                    ? DepthToSrvFormat(texture.desc.Format)
                                    : texture.desc.Format;
        D3D12_SHADER_RESOURCE_VIEW_DESC srvDesc{};
        srvDesc.Format = fmt;
        srvDesc.Shader4ComponentMapping =
            D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
        if (desc.cubeMap)
        {
            srvDesc.ViewDimension = D3D12_SRV_DIMENSION_TEXTURECUBE;
            srvDesc.TextureCube = {.MostDetailedMip = 0,
                                   .MipLevels = desc.resourceDesc.MipLevels,
                                   .ResourceMinLODClamp = 0.0f};
        }
        else
        {
            srvDesc.ViewDimension = multiSample
                                        ? D3D12_SRV_DIMENSION_TEXTURE2DMS
                                        : D3D12_SRV_DIMENSION_TEXTURE2D;
            srvDesc.Texture2D = {
                .MostDetailedMip = 0,
                .MipLevels = static_cast<UINT>(desc.resourceDesc.MipLevels),
                .PlaneSlice = 0,
                .ResourceMinLODClamp = 0.0f};
        }

        texture.srvDescriptor = mPassDescriptorHeap.AllocReservedDescriptor();
        mDevice->CreateShaderResourceView(resource, &srvDesc,
                                          texture.srvDescriptor.handleCpu);
    }
    if (desc.viewFlags & TextureView_Dsv)
    {
        D3D12_DEPTH_STENCIL_VIEW_DESC dsvDesc{};
        dsvDesc.Format = DepthToDsvFormat(texture.desc.Format);
        if (desc.cubeMap)
        {
            dsvDesc.ViewDimension = multiSample
                                        ? D3D12_DSV_DIMENSION_TEXTURE2DMSARRAY
                                        : D3D12_DSV_DIMENSION_TEXTURE2DARRAY;
            dsvDesc.Texture2DArray = {.MipSlice = 0,
                                      .FirstArraySlice = 0,
                                      .ArraySize =
                                          desc.resourceDesc.DepthOrArraySize};
        }
        else
        {
            dsvDesc.ViewDimension = multiSample
                                        ? D3D12_DSV_DIMENSION_TEXTURE2DMS
                                        : D3D12_DSV_DIMENSION_TEXTURE2D;
            dsvDesc.Texture2D = {.MipSlice = 0};
        }
        texture.dsvDescriptor = mDsvStagingHeap.AllocDescriptor();
        mDevice->CreateDepthStencilView(resource, &dsvDesc,
                                        texture.dsvDescriptor.handleCpu);
    }
    if (desc.viewFlags & TextureView_Rtv)
    {
        const D3D12_RENDER_TARGET_VIEW_DESC rtvDesc{
            .Format = texture.desc.Format,
            .ViewDimension = multiSample ? D3D12_RTV_DIMENSION_TEXTURE2DMS
                                         : D3D12_RTV_DIMENSION_TEXTURE2D,
            .Texture2DMS = {}};
        texture.rtvDescriptor = mRtvStagingHeap.AllocDescriptor();
        mDevice->CreateRenderTargetView(resource, &rtvDesc,
                                        texture.rtvDescriptor.handleCpu);
    }
    if (desc.viewFlags & TextureView_Uav)
    {
        const D3D12_UNORDERED_ACCESS_VIEW_DESC uavDesc{
            .Format = texture.desc.Format,
            .ViewDimension = multiSample ? D3D12_UAV_DIMENSION_TEXTURE2DMS
                                         : D3D12_UAV_DIMENSION_TEXTURE2D,
            .Texture2D = {}};
        texture.uavDescriptor = mPassDescriptorHeap.AllocReservedDescriptor();
        mDevice->CreateUnorderedAccessView(resource, nullptr, &uavDesc,
                                           texture.uavDescriptor.handleCpu);
    }

    return true;
}

bool Device::CreateBuffer(const BufferDesc& desc, GPUBuffer& buffer)
{
    D3D12_HEAP_TYPE heapType = {};
    switch (desc.access)
    {
    case BufferAccess::GPULocal: heapType = D3D12_HEAP_TYPE_DEFAULT; break;
    case BufferAccess::Upload: heapType = D3D12_HEAP_TYPE_UPLOAD; break;
    case BufferAccess::GPUUpload: heapType = D3D12_HEAP_TYPE_GPU_UPLOAD; break;
    case BufferAccess::Readback: heapType = D3D12_HEAP_TYPE_READBACK; break;
    default: break;
    }
    D3D12_RESOURCE_DESC resourceDesc =
        DX12::Utils::BufferResourceDesc(desc.size);
    if (desc.viewFlags & BufferView_Uav)
    {
        resourceDesc.Flags |= D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS;
    }

    const D3D12_RESOURCE_STATES initState = D3D12_RESOURCE_STATE_COMMON;

    buffer.type = GPUResourceType::Buffer;
    buffer.desc = resourceDesc;
    buffer.state = initState;
    buffer.resourceOffset = 0;
    buffer.resourceSize = desc.size;
    buffer.srvDescriptor.index = buffer.uavDescriptor.index =
        buffer.cbvDescriptor.index = static_cast<DescriptorIndex>(-1);

    const D3D12MA::ALLOCATION_DESC allocDesc{
        .Flags = D3D12MA::ALLOCATION_FLAG_NONE,
        .HeapType = heapType,
        .ExtraHeapFlags = D3D12_HEAP_FLAG_NONE,
        .CustomPool = nullptr,
        .pPrivateData = nullptr};

    HR_CHECK(mAllocator->CreateResource(&allocDesc, &resourceDesc, initState,
                                        nullptr, &buffer.allocation,
                                        IID_PPV_ARGS(&buffer.resource)));

    buffer.gpuAddress = buffer.resource->GetGPUVirtualAddress();
    buffer.stride = desc.stride;
    if (desc.access == BufferAccess::Upload ||
        desc.access == BufferAccess::GPUUpload ||
        desc.access == BufferAccess::Readback)
    {
        buffer.resource->Map(0, nullptr,
                             reinterpret_cast<void**>(&buffer.mapped));
    }

    if (desc.viewFlags & BufferView_Cbv)
    {
        const D3D12_CONSTANT_BUFFER_VIEW_DESC viewDesc{
            .BufferLocation = buffer.gpuAddress,
            .SizeInBytes = static_cast<UINT>(desc.size)};
        buffer.cbvDescriptor = mPassDescriptorHeap.AllocReservedDescriptor();
        mDevice->CreateConstantBufferView(&viewDesc,
                                          buffer.cbvDescriptor.handleCpu);
    }
    if (desc.viewFlags & BufferView_Srv)
    {
        const UINT numElements =
            static_cast<UINT>(desc.stride == 0 ? 1 : desc.size / desc.stride);
        const D3D12_SHADER_RESOURCE_VIEW_DESC viewDesc{
            .Format = resourceDesc.Format,
            .ViewDimension = D3D12_SRV_DIMENSION_BUFFER,
            .Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING,
            .Buffer = D3D12_BUFFER_SRV{.FirstElement = 0,
                                       .NumElements = numElements,
                                       .StructureByteStride =
                                           static_cast<UINT>(desc.stride),
                                       .Flags = D3D12_BUFFER_SRV_FLAG_NONE}};
        buffer.srvDescriptor = mPassDescriptorHeap.AllocReservedDescriptor();
        mDevice->CreateShaderResourceView(buffer.resource, &viewDesc,
                                          buffer.srvDescriptor.handleCpu);
    }
    if (desc.viewFlags & BufferView_Uav)
    {
        const UINT numElements =
            static_cast<UINT>(desc.stride == 0 ? 1 : desc.size / desc.stride);
        const D3D12_UNORDERED_ACCESS_VIEW_DESC viewDesc{
            .Format = resourceDesc.Format,
            .ViewDimension = D3D12_UAV_DIMENSION_BUFFER,
            .Buffer = {
                .FirstElement = 0,
                .NumElements = numElements,
                .StructureByteStride = static_cast<UINT>(desc.stride),
                .CounterOffsetInBytes = 0,
                .Flags = D3D12_BUFFER_UAV_FLAG_NONE,
            }};
        buffer.uavDescriptor = mPassDescriptorHeap.AllocReservedDescriptor();
        mDevice->CreateUnorderedAccessView(buffer.resource, nullptr, &viewDesc,
                                           buffer.uavDescriptor.handleCpu);
    }

    return true;
}

Descriptor Device::CreateSRV(GPUBuffer& buffer, usize offset, usize size,
                             DXGI_FORMAT format)
{
    auto getStrideForFormat = [](DXGI_FORMAT fmt) -> UINT {
        switch (fmt)
        {
        case DXGI_FORMAT_R32G32B32A32_FLOAT: return 16;
        case DXGI_FORMAT_R32G32B32_FLOAT: return 12;
        case DXGI_FORMAT_R32G32_FLOAT: return 8;
        default:
            ASSERT(false); // I'm too lazy, will add more when things break
            return 0;
        }
    };

    const UINT stride = getStrideForFormat(format);
    ASSERT(offset % stride == 0);

    const D3D12_SHADER_RESOURCE_VIEW_DESC viewDesc{
        .Format = format,
        .ViewDimension = D3D12_SRV_DIMENSION_BUFFER,
        .Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING,
        .Buffer =
            D3D12_BUFFER_SRV{.FirstElement = static_cast<UINT>(offset / stride),
                             .NumElements = static_cast<UINT>(size / stride),
                             .StructureByteStride = 0,
                             .Flags = D3D12_BUFFER_SRV_FLAG_NONE}};
    Descriptor descriptor = mPassDescriptorHeap.AllocReservedDescriptor();
    mDevice->CreateShaderResourceView(buffer.resource, &viewDesc,
                                      descriptor.handleCpu);
    return descriptor;
}

Descriptor Device::CreateArrayDSV(Texture& texture, usize mip, usize firstIndex,
                                  usize count, DXGI_FORMAT format)
{
    const D3D12_DEPTH_STENCIL_VIEW_DESC viewDesc{
        .Format = format,
        .ViewDimension = D3D12_DSV_DIMENSION_TEXTURE2DARRAY,
        .Flags = D3D12_DSV_FLAG_NONE,
        .Texture2DArray = {.MipSlice = static_cast<UINT>(mip),
                           .FirstArraySlice = static_cast<UINT>(firstIndex),
                           .ArraySize = static_cast<UINT>(count)}};
    Descriptor descriptor = mDsvStagingHeap.AllocDescriptor();
    mDevice->CreateDepthStencilView(texture.resource, &viewDesc,
                                    descriptor.handleCpu);
    return descriptor;
}

Descriptor Device::CreateArrayUAV(Texture& texture, usize mip, usize firstIndex,
                                  usize count, DXGI_FORMAT format)
{
    const D3D12_UNORDERED_ACCESS_VIEW_DESC viewDesc{
        .Format = format,
        .ViewDimension = D3D12_UAV_DIMENSION_TEXTURE2DARRAY,
        .Texture2DArray = {.MipSlice = static_cast<UINT>(mip),
                           .FirstArraySlice = static_cast<UINT>(firstIndex),
                           .ArraySize = static_cast<UINT>(count)}};
    Descriptor descriptor = mPassDescriptorHeap.AllocReservedDescriptor();
    mDevice->CreateUnorderedAccessView(texture.resource, nullptr, &viewDesc,
                                       descriptor.handleCpu);
    return descriptor;
}

void Device::DestroyPipeline(Pipeline& pipeline)
{
    SafeRelease(pipeline.pipeline);
}

void Device::DestroyContext(Context& context)
{
    SafeRelease(context.cmdList);
    for (ID3D12CommandAllocator*& alloc : context.cmdAllocators)
    {
        SafeRelease(alloc);
    }
}

void Device::DestroyTexture(Texture& texture)
{
    if (texture.dsvDescriptor.handleCpu.ptr)
    {
        mDsvStagingHeap.FreeDescriptor(texture.dsvDescriptor);
        texture.dsvDescriptor = {};
    }
    if (texture.rtvDescriptor.handleCpu.ptr)
    {
        mRtvStagingHeap.FreeDescriptor(texture.rtvDescriptor);
        texture.rtvDescriptor = {};
    }
    if (texture.srvDescriptor.handleCpu.ptr)
    {
        mPassDescriptorHeap.FreeReservedDescriptor(texture.srvDescriptor);
        texture.srvDescriptor = {};
    }
    if (texture.uavDescriptor.handleCpu.ptr)
    {
        mPassDescriptorHeap.FreeReservedDescriptor(texture.uavDescriptor);
        texture.uavDescriptor = {};
    }
    SafeRelease(texture.resource);
    SafeRelease(texture.allocation);
}

void Device::DestroyBuffer(GPUBuffer& buffer)
{
    if (buffer.cbvDescriptor.handleCpu.ptr)
    {
        mPassDescriptorHeap.FreeReservedDescriptor(buffer.cbvDescriptor);
        buffer.cbvDescriptor = {};
    }
    if (buffer.srvDescriptor.handleCpu.ptr)
    {
        mPassDescriptorHeap.FreeReservedDescriptor(buffer.srvDescriptor);
        buffer.srvDescriptor = {};
    }
    if (buffer.uavDescriptor.handleCpu.ptr)
    {
        mPassDescriptorHeap.FreeReservedDescriptor(buffer.uavDescriptor);
        buffer.uavDescriptor = {};
    }
    if (buffer.mapped)
    {
        buffer.resource->Unmap(0, nullptr);
        buffer.mapped = nullptr;
    }
    SafeRelease(buffer.resource);
    SafeRelease(buffer.allocation);
}

Receipt Device::SubmitContext(Context* ctx)
{
    ctx->cmdList->Close();
    ID3D12CommandList* list = ctx->cmdList;

    QueueType queueType;
    if (ctx->type == ContextType::Graphics)
        queueType = QueueType::Graphics;
    else if (ctx->type == ContextType::Compute)
        queueType = QueueType::Compute;
    else
    {
        ASSERT(false);
        return Receipt{};
    }

    Queue& queue = GetQueue(queueType);
    queue.queue->ExecuteCommandLists(1, &list);
    queue.queue->Signal(queue.fence, ++queue.fenceValue);

    return Receipt{.queueType = queueType, .fenceValue = queue.fenceValue};
}

void Device::WaitOnWork(const Receipt& receipt, WaitType type)
{
    Queue& submittedQueue = GetQueue(receipt.queueType);
    if (type == WaitType::CPU)
    {
        if (submittedQueue.fence->GetCompletedValue() < receipt.fenceValue)
        {
            submittedQueue.fence->SetEventOnCompletion(
                receipt.fenceValue, submittedQueue.fenceEventHandle);
            WaitForSingleObject(submittedQueue.fenceEventHandle, INFINITE);
        }
        return;
    }

    QueueType queueType;
    if (type == WaitType::Graphics)
        queueType = QueueType::Graphics;
    else if (type == WaitType::Compute)
        queueType = QueueType::Compute;
    else
    {
        ASSERT(false);
        return;
    }

    Queue& queue = GetQueue(queueType);
    queue.queue->Wait(submittedQueue.fence, receipt.fenceValue);
}

Queue& Device::GetQueue(QueueType type)
{
    switch (type)
    {
    case QueueType::Graphics: return mGraphicsQueue;
    case QueueType::Compute: return mComputeQueue;
    default: __assume(false);
    }
}

void Device::ImGuiAllocSrv([[maybe_unused]] struct ImGui_ImplDX12_InitInfo* info,
                           D3D12_CPU_DESCRIPTOR_HANDLE* outCpu,
                           D3D12_GPU_DESCRIPTOR_HANDLE* outGpu)
{
    const Descriptor descriptor = mPassDescriptorHeap.AllocReservedDescriptor();
    *outCpu = descriptor.handleCpu;
    *outGpu = descriptor.handleGpu;
}

void Device::ImGuiFreeSrv([[maybe_unused]] struct ImGui_ImplDX12_InitInfo* info,
                          D3D12_CPU_DESCRIPTOR_HANDLE cpu,
                          D3D12_GPU_DESCRIPTOR_HANDLE gpu)
{
    mPassDescriptorHeap.FreeReservedDescriptor(cpu, gpu);
}

} // namespace Graphics
