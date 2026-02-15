#include "DX12Renderer.h"
#include "Scene.h"
#include <d3dcompiler.h>
#include "Utility.h"
#include "Win32Common.h"
#include "Window.h"
#include "Math.h"
#include "DX12Utils.h"

namespace DX12
{

struct Vertex
{
    Math::Float3 pos;
    Math::Float4 color;
};

struct SubmeshGeometry
{
    UINT indexBase;
    UINT indexCount;
    UINT vertexBase;
    UINT vertexCount;
};

static const Vertex BOX_VERTICES[] = {
    // Front face
    { {-0.5f, -0.5f, 0.5f}, {1, 0, 0, 1}}, // 0 - Red
    {  {0.5f, -0.5f, 0.5f}, {0, 1, 0, 1}}, // 1 - Green
    {   {0.5f, 0.5f, 0.5f}, {0, 0, 1, 1}}, // 2 - Blue
    {  {-0.5f, 0.5f, 0.5f}, {1, 1, 0, 1}}, // 3 - Yellow

    // Back face
    {{-0.5f, -0.5f, -0.5f}, {1, 0, 1, 1}}, // 4 - Magenta
    { {0.5f, -0.5f, -0.5f}, {0, 1, 1, 1}}, // 5 - Cyan
    {  {0.5f, 0.5f, -0.5f}, {1, 1, 1, 1}}, // 6 - White
    { {-0.5f, 0.5f, -0.5f}, {0, 0, 0, 1}}, // 7 - Black
};

static constexpr u16 BOX_INDICES[] = {
    // Front face
    0, 1, 2, 0, 2, 3,

    // Right face
    1, 5, 6, 1, 6, 2,

    // Back face
    5, 4, 7, 5, 7, 6,

    // Left face
    4, 0, 3, 4, 3, 7,

    // Top face
    3, 2, 6, 3, 6, 7,

    // Bottom face
    4, 5, 1, 4, 1, 0};

static constexpr usize VERTEX_BUFFER_SIZE = 4 << 20;
static constexpr usize INDEX_BUFFER_SIZE = 1 << 20;
static constexpr usize TEMP_BUFFER_SIZE = 1 << 20;
static constexpr usize UPLOAD_BUFFER_SIZE = 1 << 20;

static ID3DBlob* LoadBinary(const char* fname)
{
    const HANDLE file =
        CreateFileA(fname, GENERIC_READ, FILE_SHARE_READ, nullptr,
                    OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return nullptr;

    const DWORD size = GetFileSize(file, nullptr);
    if (size == INVALID_FILE_SIZE)
    {
        CloseHandle(file);
        return nullptr;
    }

    ID3DBlob* blob;
    if (FAILED(D3DCreateBlob(size, &blob)))
    {
        CloseHandle(file);
        return nullptr;
    }

    DWORD bytesRead;
    if (ReadFile(file, blob->GetBufferPointer(), size, &bytesRead, nullptr) ==
            FALSE ||
        bytesRead != size)
    {
        CloseHandle(file);
        return nullptr;
    }

    CloseHandle(file);
    return blob;
}

Renderer* Renderer::sInstance = nullptr;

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
    // 1 constant buffer view per frame in flight
    mCbvHeap.Init(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, FramesInFlight, true);
}

void Renderer::InitViews()
{
    // for (UINT i = 0; i < FramesInFlight; i++)
    // {
    //     const D3D12_CONSTANT_BUFFER_VIEW_DESC viewDesc = {
    //         .BufferLocation =
    //             mConstantBuffer.GetGPUAddress() + CONSTANT_BUFFER_SIZE,
    //         .SizeInBytes = 256};
    //     mDevice->CreateConstantBufferView(&viewDesc,
    //     mCbvHeap.GetHandleCpu(i));
    // }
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

    mTempBuffer.Init(TEMP_BUFFER_SIZE);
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
    for (usize i = 0; i < FramesInFlight; i++)
    {
        HR_CHECK(mDevice->CreateCommandAllocator(
            D3D12_COMMAND_LIST_TYPE_DIRECT,
            IID_PPV_ARGS(&mFrameResources[i].cmdAllocator)));
    }
}

void Renderer::InitPipeline()
{
    D3D12_DESCRIPTOR_RANGE cbvRange;
    cbvRange.RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_CBV;
    cbvRange.NumDescriptors = 1;
    cbvRange.BaseShaderRegister = 0;
    cbvRange.RegisterSpace = 0;
    cbvRange.OffsetInDescriptorsFromTableStart =
        D3D12_DESCRIPTOR_RANGE_OFFSET_APPEND;

    D3D12_ROOT_PARAMETER rootParam;
    rootParam.ParameterType = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE;
    rootParam.DescriptorTable.NumDescriptorRanges = 1;
    rootParam.DescriptorTable.pDescriptorRanges = &cbvRange;
    rootParam.ShaderVisibility = D3D12_SHADER_VISIBILITY_VERTEX;

    D3D12_ROOT_SIGNATURE_DESC rootSignatureDesc;
    rootSignatureDesc.NumParameters = 1;
    rootSignatureDesc.pParameters = &rootParam;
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

    ID3DBlob* vsBlob = LoadBinary("Assets\\Shaders\\Basic_vs.cso");
    ID3DBlob* psBlob = LoadBinary("Assets\\Shaders\\Basic_ps.cso");
    ASSERT(vsBlob && psBlob);

    const D3D12_SHADER_BYTECODE vsCode = {
        .pShaderBytecode = vsBlob->GetBufferPointer(),
        .BytecodeLength = vsBlob->GetBufferSize()};

    const D3D12_SHADER_BYTECODE psCode = {
        .pShaderBytecode = psBlob->GetBufferPointer(),
        .BytecodeLength = psBlob->GetBufferSize()};

    const D3D12_INPUT_ELEMENT_DESC elementDescs[] = {
        {.SemanticName = "POSITION",
         .SemanticIndex = 0,
         .Format = DXGI_FORMAT_R32G32B32_FLOAT,
         .InputSlot = 0,
         .AlignedByteOffset = offsetof(Vertex,   pos),
         .InputSlotClass = D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,
         .InstanceDataStepRate = 0},
        {   .SemanticName = "COLOR",
         .SemanticIndex = 0,
         .Format = DXGI_FORMAT_R32G32B32A32_FLOAT,
         .InputSlot = 0,
         .AlignedByteOffset = offsetof(Vertex, color),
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
    pipelineDesc.InputLayout.NumElements = 2;
    pipelineDesc.InputLayout.pInputElementDescs = elementDescs;
    pipelineDesc.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
    pipelineDesc.NumRenderTargets = 1;
    pipelineDesc.RTVFormats[0] = BackBufferFormat;
    pipelineDesc.DSVFormat = DepthStencilFormat;
    pipelineDesc.SampleDesc.Count = 1;
    pipelineDesc.SampleDesc.Quality = 0;

    HR_CHECK(mDevice->CreateGraphicsPipelineState(
        &pipelineDesc, IID_PPV_ARGS(&mPipelineState)));

    vsBlob->Release();
    psBlob->Release();
}

void Renderer::Init()
{
    ASSERT(!sInstance);
    sInstance = this;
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

    InitViews();

    InitPipeline();

    UploadInitial();
}

void Renderer::UploadInitial()
{
    mUploadBuffer.Init(UPLOAD_BUFFER_SIZE);
    const UploadContext ctx = mUploadBuffer.ResourceUploadBegin(
        sizeof(BOX_VERTICES) + sizeof(BOX_INDICES),
        D3D12_DEFAULT_RESOURCE_PLACEMENT_ALIGNMENT);
    memcpy(ctx.mapped, BOX_VERTICES, sizeof(BOX_VERTICES));
    memcpy(ctx.mapped + sizeof(BOX_VERTICES), BOX_INDICES, sizeof(BOX_INDICES));

    ctx.cmdList->CopyBufferRegion(mVertexBuffer, 0, ctx.buffer,
                                  ctx.bufferOffset, sizeof(BOX_VERTICES));

    ctx.cmdList->CopyBufferRegion(mIndexBuffer, 0, ctx.buffer,
                                  ctx.bufferOffset + sizeof(BOX_VERTICES),
                                  sizeof(BOX_INDICES));

    mUploadBuffer.ResourceUploadSubmit(ctx);

    mUploadBuffer.Flush();
}

void Renderer::Shutdown()
{
    FlushCommandQueue();
    mUploadBuffer.Flush();

    mCmdList->Release();
    mDirectCmdAlloc->Release();
    for (usize i = 0; i < FramesInFlight; i++)
    {
        mFrameResources[i].cmdAllocator->Release();
    }

    mUploadBuffer.Shutdown();
    mTempBuffer.Shutdown();
    mVertexBuffer->Release();
    mIndexBuffer->Release();
    mDepthStencilBuffer->Release();

    mPipelineState->Release();
    mRootSignature->Release();

    mRtvHeap.Free();
    mDsvHeap.Free();
    mCbvHeap.Free();

    for (UINT i = 0; i < SwapchainLength; i++)
    {
        mSwapchainBuffers[i]->Release();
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

void Renderer::Render(const Scene& scene)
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

    const RenderView renderView = scene.GetRenderView();
    TempBuffer::Mem mem =
        mTempBuffer.Alloc(sizeof(renderView.worldToProj),
                          D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT);
    memcpy(mem.cpuMem, &renderView.worldToProj, sizeof(renderView.worldToProj));
    const D3D12_CONSTANT_BUFFER_VIEW_DESC cbvDesc = {
        .BufferLocation = mem.gpuMem,
        .SizeInBytes =
            AlignUp<u32>(sizeof(renderView.worldToProj),
                         D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT)};
    mDevice->CreateConstantBufferView(&cbvDesc,
                                      mCbvHeap.GetHandleCpu(mFrameIndex));

    const D3D12_CPU_DESCRIPTOR_HANDLE backBufferView = GetBackBufferView();
    const D3D12_CPU_DESCRIPTOR_HANDLE depthStencilView = GetDepthStencilView();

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

    const FLOAT clearColor[] = {0.0f, 0.0f, 0.0f, 1.0f};
    mCmdList->ClearRenderTargetView(GetBackBufferView(), clearColor, 0,
                                    nullptr);
    mCmdList->ClearDepthStencilView(
        GetDepthStencilView(), D3D12_CLEAR_FLAG_DEPTH, 1.0f, 0, 0, nullptr);

    mCmdList->OMSetRenderTargets(1, &backBufferView, true, &depthStencilView);

    ID3D12DescriptorHeap* const heaps[] = {mCbvHeap.Get()};

    mCmdList->SetDescriptorHeaps(1, heaps);

    mCmdList->SetPipelineState(mPipelineState);
    mCmdList->SetGraphicsRootSignature(mRootSignature);
    mCmdList->SetGraphicsRootDescriptorTable(
        0, mCbvHeap.GetHandleGpu(mFrameIndex));
    mCmdList->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    D3D12_VERTEX_BUFFER_VIEW bufferView;
    bufferView.BufferLocation = mVertexBuffer->GetGPUVirtualAddress();
    bufferView.SizeInBytes = sizeof(BOX_VERTICES);
    bufferView.StrideInBytes = sizeof(Vertex);
    mCmdList->IASetVertexBuffers(0, 1, &bufferView);

    D3D12_INDEX_BUFFER_VIEW indexView;
    indexView.BufferLocation = mIndexBuffer->GetGPUVirtualAddress();
    indexView.SizeInBytes = sizeof(BOX_INDICES);
    indexView.Format = DXGI_FORMAT_R16_UINT;
    mCmdList->IASetIndexBuffer(&indexView);

    mCmdList->DrawIndexedInstanced(sizeof(BOX_INDICES) / sizeof(u16), 1, 0, 0,
                                   0);

    const D3D12_RESOURCE_BARRIER barrier2 = Utils::ResourceBarrier(
        mSwapchainBuffers[mSwapchainIndex], D3D12_RESOURCE_STATE_RENDER_TARGET,
        D3D12_RESOURCE_STATE_PRESENT);

    mCmdList->ResourceBarrier(1, &barrier2);
    mCmdList->Close();

    ID3D12CommandList* commands[] = {mCmdList};
    mCmdQueue->ExecuteCommandLists(1, commands);
    HR_CHECK(mSwapChain->Present(0, 0));

    frameResource.fenceValue = ++mCurrentFence;
    mCmdQueue->Signal(mFence, mCurrentFence);

    mSwapchainIndex = mSwapChain->GetCurrentBackBufferIndex();
    mFrameIndex = (mFrameIndex + 1) % FramesInFlight;
    mTempBuffer.EndFrame();
    mUploadBuffer.ClearPending();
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
