#include "GraphicsDevice.h"
#include "DX12Utils.h"
#include "Memory.h"
#include "RenderCommon.h"
#include "Win32Common.h"
#include "Window.h"
#include <cwchar>

namespace DX12
{
void GraphicsDevice::Init()
{
    mDisplayWidth = gMainWindow.GetClientWidth();
    mDisplayHeight = gMainWindow.GetClientHeight();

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
}

void GraphicsDevice::InitContext()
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

    mDevice->SetName(L"MainDevice");
    mFence->SetName(L"FrameCompleteFence");
}

void GraphicsDevice::InitQueues()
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
    mCmdQueue->SetName(L"MainGraphicsQueue");
    mDirectCmdAlloc->SetName(L"DirectCommandAllocator");
    mCmdList->SetName(L"MainCommandList");
    mCmdList->Close();
}

void GraphicsDevice::InitSwapchain()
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
    desc.Width = mDisplayWidth;
    desc.Height = mDisplayHeight;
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

void GraphicsDevice::InitDescriptorHeaps()
{
    // 1 view per back buffer
    mRtvHeap.Init(D3D12_DESCRIPTOR_HEAP_TYPE_RTV, SwapchainLength, false,
                  L"RtvHeap");
    // Only 1 depth shader view (resused)
    mDsvHeap.Init(D3D12_DESCRIPTOR_HEAP_TYPE_DSV, 1, false, L"DsvHeap");
    // Tier 1 limit
    mResourceHeap.Init(ResourceDescriptorHeapSize, L"ResourceHeap");
}

void GraphicsDevice::InitDataBuffers()
{
    constexpr D3D12_RESOURCE_DESC vertexBufferDesc =
        DX12::Utils::BufferResourceDesc(StaticVertexSize);
    constexpr D3D12_RESOURCE_DESC indexBufferDesc =
        DX12::Utils::BufferResourceDesc(StaticIndexSize);
    constexpr D3D12_HEAP_PROPERTIES heapProps =
        DX12::Utils::HeapProperties(D3D12_HEAP_TYPE_DEFAULT);

    mStaticVertexOffset = 0;
    mStaticIndexOffset = 0;

    HR_CHECK(mDevice->CreateCommittedResource(
        &heapProps, D3D12_HEAP_FLAG_NONE, &vertexBufferDesc,
        D3D12_RESOURCE_STATE_COMMON, nullptr, IID_PPV_ARGS(&mVertexBuffer)));
    HR_CHECK(GetNativeDevice()->CreateCommittedResource(
        &heapProps, D3D12_HEAP_FLAG_NONE, &indexBufferDesc,
        D3D12_RESOURCE_STATE_COMMON, nullptr, IID_PPV_ARGS(&mIndexBuffer)));

    mStaticConstantBuffer.Init(StaticConstantBufferSize,
                               L"StaticConstantBuffer");
    mUploadBuffer.Init(UploadBufferSize, L"UploadBuffer");
}

void GraphicsDevice::InitBackbuffers()
{
    for (UINT i = 0; i < SwapchainLength; i++)
    {
        if (mSwapchainBuffers[i])
        {
            mSwapchainBuffers[i]->Release();
            mSwapchainBuffers[i] = nullptr;
        }
        HR_CHECK(mSwapChain->GetBuffer(i, IID_PPV_ARGS(&mSwapchainBuffers[i])));
        wchar_t str[256];
        swprintf_s(str, L"SwapchainBuffer%d", i);
        mSwapchainBuffers[i]->SetName(str);
        mDevice->CreateRenderTargetView(mSwapchainBuffers[i], nullptr,
                                        mRtvHeap.GetHandleCpu(i));
    }
}

void GraphicsDevice::InitDepthStencilBuffer()
{
    if (mDepthStencilBuffer)
    {
        mDepthStencilBuffer->Release();
        mDepthStencilBuffer = nullptr;
    }

    const D3D12_RESOURCE_DESC desc = {
        .Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D,
        .Alignment = 0,
        .Width = mDisplayWidth,
        .Height = static_cast<UINT>(mDisplayHeight),
        .DepthOrArraySize = 1,
        .MipLevels = 1,
        .Format = DepthStencilFormat,
        .SampleDesc = {.Count = 1, .Quality = 0},
        .Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN,
        .Flags = D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL};

    const D3D12_CLEAR_VALUE clear = {
        .Format = DepthStencilFormat,
        .DepthStencil = {.Depth = 1.0f, .Stencil = 0}};

    const D3D12_HEAP_PROPERTIES heapProps =
        Utils::HeapProperties(D3D12_HEAP_TYPE_DEFAULT);

    HR_CHECK(mDevice->CreateCommittedResource(
        &heapProps, D3D12_HEAP_FLAG_NONE, &desc,
        D3D12_RESOURCE_STATE_DEPTH_WRITE, &clear,
        IID_PPV_ARGS(&mDepthStencilBuffer)));
    mDepthStencilBuffer->SetName(L"DepthStencilBuffer");

    mDevice->CreateDepthStencilView(mDepthStencilBuffer, nullptr,
                                    mDsvHeap.GetHandleCpu(0));
}

void GraphicsDevice::InitFrameResources()
{
    for (usize i = 0; i < FramesInFlight; i++)
    {
        HR_CHECK(mDevice->CreateCommandAllocator(
            D3D12_COMMAND_LIST_TYPE_DIRECT,
            IID_PPV_ARGS(&mFrameResources[i].cmdAllocator)));
        wchar_t str[256];
        swprintf_s(str, L"FrameCommandAllocator%d", static_cast<int>(i));
        mFrameResources[i].constantBuffer.Init(TempBufferSize, str);
    }
}

void GraphicsDevice::Shutdown()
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

void GraphicsDevice::ResizeDrawWindow(int width, int height)
{
    if (width == static_cast<int>(mDisplayWidth) &&
        height == static_cast<int>(mDisplayHeight))
        return;

    mDisplayWidth = width;
    mDisplayHeight = height;

    FlushCommandQueue();

    InitSwapchain();
    InitBackbuffers();
    InitDepthStencilBuffer();
}

MeshGeometry GraphicsDevice::UploadMesh(Span<const Vertex> vertices,
                                        Span<const u16> indices)
{
    const usize vertexSize = vertices.Size() * sizeof(Vertex);
    const usize indexSize = indices.Size() * sizeof(u16);

    const UploadContext ctx =
        mUploadBuffer.ResourceUploadBegin(vertexSize + indexSize, 0);
    std::memcpy(ctx.mapped, vertices.Data(), vertexSize);
    std::memcpy(ctx.mapped + vertexSize, indices.Data(), indexSize);
    ctx.cmdList->CopyBufferRegion(mVertexBuffer, mStaticVertexOffset,
                                  ctx.buffer, ctx.bufferOffset, vertexSize);
    ctx.cmdList->CopyBufferRegion(mIndexBuffer, mStaticIndexOffset, ctx.buffer,
                                  ctx.bufferOffset + vertexSize, indexSize);
    mUploadBuffer.ResourceUploadSubmit(ctx);

    const MeshGeometry ret = {.vertexOffset =
                                  mStaticVertexOffset / sizeof(Vertex),
                              .vertexCount = vertices.Size(),
                              .indexOffset = mStaticIndexOffset / sizeof(u16),
                              .indexCount = indices.Size()};

    mStaticVertexOffset += vertexSize;
    mStaticIndexOffset += indexSize;

    return ret;
}

Texture* GraphicsDevice::CreateTexture(const D3D12_RESOURCE_DESC& desc,
                                       const void* data)
{
    const D3D12_HEAP_PROPERTIES heapProps =
        DX12::Utils::HeapProperties(D3D12_HEAP_TYPE_DEFAULT);

    ID3D12Resource* resource;
    HR_CHECK(mDevice->CreateCommittedResource(
        &heapProps, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_COMMON,
        nullptr, IID_PPV_ARGS(&resource)));

    const usize numResources = desc.DepthOrArraySize * desc.MipLevels;

    ArenaScope arenaScope{gScratchAllocator};
    auto* footprints =
        arenaScope.AllocateArr<D3D12_PLACED_SUBRESOURCE_FOOTPRINT>(
            numResources);
    auto* rowSizes = arenaScope.AllocateArr<UINT64>(numResources);
    auto* numRows = arenaScope.AllocateArr<UINT>(numResources);

    UINT64 totalBytes;
    mDevice->GetCopyableFootprints(&desc, 0, static_cast<UINT>(numResources), 0,
                                   nullptr, nullptr, nullptr, &totalBytes);

    const UploadContext uploadCtx = mUploadBuffer.ResourceUploadBegin(
        totalBytes, D3D12_TEXTURE_DATA_PLACEMENT_ALIGNMENT);

    mDevice->GetCopyableFootprints(&desc, 0, static_cast<UINT>(numResources),
                                   uploadCtx.bufferOffset, footprints, numRows,
                                   rowSizes, nullptr);

    const u8* texData = static_cast<const u8*>(data);
    for (usize i = 0; i < numResources; i++)
    {
        u8* dst =
            uploadCtx.mapped + (footprints[i].Offset - uploadCtx.bufferOffset);
        for (usize row = 0; row < numRows[i]; row++)
        {
            std::memcpy(dst + row * footprints[i].Footprint.RowPitch, texData,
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

        uploadCtx.cmdList->CopyTextureRegion(&dstRegion, 0, 0, 0, &srcRegion,
                                             nullptr);
    }
    mUploadBuffer.ResourceUploadSubmit(uploadCtx);

    Texture* tex = new Texture{.resource = resource,
                               .dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D,
                               .format = desc.Format,
                               .mipCount = desc.MipLevels,
                               .arrayCount = desc.DepthOrArraySize,
                               .width = desc.Width,
                               .height = desc.Height,
                               .depth = desc.DepthOrArraySize,
                               .descriptorIndex =
                                   mResourceHeap.AllocateBindlessDescriptor()};

    // TODO: Don't hardcode view dimension
    const D3D12_SHADER_RESOURCE_VIEW_DESC srvDesc = {
        .Format = tex->format,
        .ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D,
        .Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING,
        .Texture2D = {.MostDetailedMip = 0,
                      .MipLevels = static_cast<UINT>(desc.MipLevels),
                      .PlaneSlice = 0,
                      .ResourceMinLODClamp = 0.0f}};

    mDevice->CreateShaderResourceView(
        resource, &srvDesc,
        mResourceHeap.GetCpuHandleForIndex(tex->descriptorIndex));

    return tex;
}

void GraphicsDevice::FlushCommandQueue()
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

ID3D12GraphicsCommandList* GraphicsDevice::BeginCommandList()
{
    HR_CHECK(
        mCmdList->Reset(mFrameResources[mFrameIndex].cmdAllocator, nullptr));
    ID3D12DescriptorHeap* const heaps[] = {mResourceHeap.GetDescriptorHeap()};
    mCmdList->SetDescriptorHeaps(1, heaps);
    return mCmdList;
}

void GraphicsDevice::WaitForPreviousFrame()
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
}

void GraphicsDevice::SubmitCommands()
{
    mCmdList->Close();
    ID3D12CommandList* commands[] = {mCmdList};
    mCmdQueue->ExecuteCommandLists(1, commands);
    HR_CHECK(mSwapChain->Present(0, 0));

    mFrameResources[mFrameIndex].fenceValue = ++mCurrentFence;
    mCmdQueue->Signal(mFence, mCurrentFence);

    mSwapchainIndex = mSwapChain->GetCurrentBackBufferIndex();
    mFrameResources[mFrameIndex].constantBuffer.RestoreMarker(0);
    mFrameIndex = (mFrameIndex + 1) % FramesInFlight;
    mUploadBuffer.ClearPending();
}

void GraphicsDevice::ClearBackBuffer(ID3D12GraphicsCommandList* cmd,
                                     const Math::Float4& color)
{
    cmd->ClearRenderTargetView(mRtvHeap.GetHandleCpu(mSwapchainIndex),
                               reinterpret_cast<const FLOAT*>(&color), 0,
                               nullptr);
}

void GraphicsDevice::ClearDepthBuffer(ID3D12GraphicsCommandList* cmd,
                                      float value)
{
    cmd->ClearDepthStencilView(mDsvHeap.GetHandleCpu(0), D3D12_CLEAR_FLAG_DEPTH,
                               value, 0, 0, nullptr);
}

void GraphicsDevice::FinishUploads()
{
    mUploadBuffer.Flush();
}

PipelineState GraphicsDevice::CreatePipeline(
    const D3D12_GRAPHICS_PIPELINE_STATE_DESC& desc)
{
    ID3D12PipelineState* pipeline;
    HR_CHECK(
        mDevice->CreateGraphicsPipelineState(&desc, IID_PPV_ARGS(&pipeline)));
    return {pipeline, desc.pRootSignature};
}

void GraphicsDevice::BindPipeline(const PipelineState& pipeline,
                                  ID3D12GraphicsCommandList* cmd)
{
    cmd->SetPipelineState(pipeline.pipeline);
    cmd->SetGraphicsRootSignature(pipeline.rootSignature);
}

void GraphicsDevice::BindDefaultVertexIndexBuffers(
    ID3D12GraphicsCommandList* cmd)
{
    D3D12_VERTEX_BUFFER_VIEW bufferView;
    bufferView.BufferLocation = mVertexBuffer->GetGPUVirtualAddress();
    bufferView.SizeInBytes = StaticVertexSize;
    bufferView.StrideInBytes = sizeof(Vertex);
    cmd->IASetVertexBuffers(0, 1, &bufferView);

    D3D12_INDEX_BUFFER_VIEW indexView;
    indexView.BufferLocation = mIndexBuffer->GetGPUVirtualAddress();
    indexView.SizeInBytes = StaticIndexSize;
    indexView.Format = DXGI_FORMAT_R16_UINT;
    cmd->IASetIndexBuffer(&indexView);
}

void GraphicsDevice::BindTempConstantBuffer(ID3D12GraphicsCommandList* cmdList,
                                            const void* data, usize dataSize,
                                            u32 index)
{
    const ConstantBufferMem mem =
        mFrameResources[mFrameIndex].constantBuffer.Alloc(
            dataSize, D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT);
    std::memcpy(mem.cpuMem, data, dataSize);
    cmdList->SetGraphicsRootConstantBufferView(index, mem.gpuMem);
}
} // namespace DX12
