#include "DX12Renderer.h"
#include <cassert>
#include "Win32Common.h"
#include "Window.h"

DX12Renderer::DX12Renderer(const Window& window)
{
    m_clientWidth = window.GetClientWidth();
    m_clientHeight = window.GetClientHeight();

    UINT debugFlags = 0;
#ifdef _DEBUG
    ID3D12Debug* dc;
    HR_CHECK(D3D12GetDebugInterface(IID_PPV_ARGS(&dc)));
    HR_CHECK(dc->QueryInterface(IID_PPV_ARGS(&m_debugController)));
    m_debugController->EnableDebugLayer();
    m_debugController->SetEnableGPUBasedValidation(TRUE);
    dc->Release();
    debugFlags = DXGI_CREATE_FACTORY_DEBUG;
#endif

    HR_CHECK(CreateDXGIFactory2(debugFlags, IID_PPV_ARGS(&m_dxgiFactory)));
    HR_CHECK(D3D12CreateDevice(nullptr, D3D_FEATURE_LEVEL_12_0,
                               IID_PPV_ARGS(&m_device)));
    HR_CHECK(m_device->CreateFence(0, D3D12_FENCE_FLAG_NONE,
                                   IID_PPV_ARGS(&m_fence)));

    m_rtvDescriptorSize = m_device->GetDescriptorHandleIncrementSize(
        D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
    m_dsvDescriptorSize = m_device->GetDescriptorHandleIncrementSize(
        D3D12_DESCRIPTOR_HEAP_TYPE_DSV);
    m_cbvSrvDescriptorSize = m_device->GetDescriptorHandleIncrementSize(
        D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);

    D3D12_FEATURE_DATA_MULTISAMPLE_QUALITY_LEVELS msQualityLevels;
    msQualityLevels.Format = BACK_BUFFER_FORMAT;
    msQualityLevels.SampleCount = SAMPLE_COUNT;
    msQualityLevels.Flags = D3D12_MULTISAMPLE_QUALITY_LEVELS_FLAG_NONE;
    msQualityLevels.NumQualityLevels = 0;
    HR_CHECK(m_device->CheckFeatureSupport(
        D3D12_FEATURE_MULTISAMPLE_QUALITY_LEVELS, &msQualityLevels,
        sizeof(msQualityLevels)));
    m_msaaQuality = msQualityLevels.NumQualityLevels;
    assert(m_msaaQuality > 0);

    D3D12_COMMAND_QUEUE_DESC queueDesc{};
    queueDesc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
    queueDesc.Flags = D3D12_COMMAND_QUEUE_FLAG_NONE;
    HR_CHECK(m_device->CreateCommandQueue(&queueDesc,
                                          IID_PPV_ARGS(&m_commandQueue)));
    HR_CHECK(m_device->CreateCommandAllocator(
        D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&m_directCommandAlloc)));
    HR_CHECK(m_device->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT,
                                         m_directCommandAlloc, nullptr,
                                         IID_PPV_ARGS(&m_commandList)));
    m_commandList->Close();
    InitSwapchain(window);

    D3D12_DESCRIPTOR_HEAP_DESC rtvHeapDesc;
    rtvHeapDesc.NumDescriptors = SWAPCHAIN_LENGTH;
    rtvHeapDesc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
    rtvHeapDesc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE;
    rtvHeapDesc.NodeMask = 0;
    HR_CHECK(
        m_device->CreateDescriptorHeap(&rtvHeapDesc, IID_PPV_ARGS(&m_rtvHeap)));

    D3D12_DESCRIPTOR_HEAP_DESC dsvHeapDesc;
    dsvHeapDesc.NumDescriptors = 1;
    dsvHeapDesc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_DSV;
    dsvHeapDesc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE;
    dsvHeapDesc.NodeMask = 0;
    HR_CHECK(
        m_device->CreateDescriptorHeap(&dsvHeapDesc, IID_PPV_ARGS(&m_dsvHeap)));

    D3D12_CPU_DESCRIPTOR_HANDLE rtvHeapHandle =
        m_rtvHeap->GetCPUDescriptorHandleForHeapStart();
    for (UINT i = 0; i < SWAPCHAIN_LENGTH; i++)
    {
        HR_CHECK(
            m_swapChain->GetBuffer(i, IID_PPV_ARGS(&m_swapchainBuffers[i])));

        m_device->CreateRenderTargetView(m_swapchainBuffers[i], nullptr,
                                         rtvHeapHandle);

        rtvHeapHandle.ptr += SIZE_T(m_rtvDescriptorSize);
    }

    D3D12_RESOURCE_DESC depthStencilDesc;
    depthStencilDesc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    depthStencilDesc.Alignment = 0;
    depthStencilDesc.Width = m_clientWidth;
    depthStencilDesc.Height = m_clientHeight;
    depthStencilDesc.DepthOrArraySize = 1;
    depthStencilDesc.MipLevels = 1;
    depthStencilDesc.Format = DEPTH_STENCIL_FORMAT;
    depthStencilDesc.SampleDesc.Count = 1; // SAMPLE_COUNT;
    depthStencilDesc.SampleDesc.Quality = m_msaaQuality - 1;
    depthStencilDesc.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;
    depthStencilDesc.Flags = D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL;

    D3D12_CLEAR_VALUE clearValue;
    clearValue.Format = DEPTH_STENCIL_FORMAT;
    clearValue.DepthStencil.Depth = 1.0f;
    clearValue.DepthStencil.Stencil = 0.0f;

    D3D12_HEAP_PROPERTIES heapProperties;
    heapProperties.Type = D3D12_HEAP_TYPE_DEFAULT;
    heapProperties.CPUPageProperty = D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
    heapProperties.MemoryPoolPreference = D3D12_MEMORY_POOL_UNKNOWN;
    heapProperties.CreationNodeMask = 0;
    heapProperties.VisibleNodeMask = 0;
    HR_CHECK(m_device->CreateCommittedResource(
        &heapProperties, D3D12_HEAP_FLAG_NONE, &depthStencilDesc,
        D3D12_RESOURCE_STATE_DEPTH_WRITE, &clearValue,
        IID_PPV_ARGS(&m_depthStencilBuffer)));

    m_device->CreateDepthStencilView(m_depthStencilBuffer, nullptr,
                                     GetDepthStencilView());

    // D3D12_RESOURCE_BARRIER transitionBarrier;
    // transitionBarrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    // transitionBarrier.Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
    // transitionBarrier.Transition.pResource = m_depthStencilBuffer;
    // transitionBarrier.Transition.Subresource =
    //     D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
    // transitionBarrier.Transition.StateBefore = D3D12_RESOURCE_STATE_COMMON;
    // transitionBarrier.Transition.StateAfter =
    // D3D12_RESOURCE_STATE_DEPTH_WRITE; m_commandList->ResourceBarrier(1,
    // &transitionBarrier);
}

DX12Renderer::~DX12Renderer()
{
    if (m_debugController)
        m_debugController->Release();
    m_dxgiFactory->Release();
    m_device->Release();
    m_fence->Release();
    m_commandQueue->Release();
    m_directCommandAlloc->Release();
    m_commandList->Release();
    m_swapChain->Release();
    m_rtvHeap->Release();
    m_dsvHeap->Release();
    for (UINT i = 0; i < SWAPCHAIN_LENGTH; i++)
    {
        m_swapchainBuffers[i]->Release();
    }
    m_depthStencilBuffer->Release();
}

void DX12Renderer::InitSwapchain(const Window& window)
{
    if (m_swapChain)
        m_swapChain->Release();

    UINT flags = 0;
    IDXGIFactory4* factory4;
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
    factory4->Release();

    // TODO: consider fullscreen swap chain
    DXGI_SWAP_CHAIN_DESC1 desc;
    desc.Width = m_clientWidth;
    desc.Height = m_clientHeight;
    desc.Format = BACK_BUFFER_FORMAT;
    desc.Stereo = FALSE;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    desc.BufferCount = SWAPCHAIN_LENGTH;
    desc.Scaling = DXGI_SCALING_STRETCH;
    desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    desc.AlphaMode = DXGI_ALPHA_MODE_UNSPECIFIED;
    desc.Flags = flags;
    IDXGISwapChain1* swapchain;
    HR_CHECK(m_dxgiFactory->CreateSwapChainForHwnd(
        m_commandQueue, reinterpret_cast<HWND>(window.GetNativeHandle()), &desc,
        nullptr, nullptr, &swapchain));
    HR_CHECK(swapchain->QueryInterface(IID_PPV_ARGS(&m_swapChain)));
}

void DX12Renderer::Render()
{
    HR_CHECK(m_directCommandAlloc->Reset());

    HR_CHECK(m_commandList->Reset(m_directCommandAlloc, nullptr));

    const D3D12_CPU_DESCRIPTOR_HANDLE backBufferView = GetBackBufferView();
    const D3D12_CPU_DESCRIPTOR_HANDLE depthStencilView = GetDepthStencilView();

    D3D12_RESOURCE_BARRIER barrier;
    barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    barrier.Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
    barrier.Transition.pResource = m_swapchainBuffers[m_swapchainIndex];
    barrier.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
    barrier.Transition.StateBefore = D3D12_RESOURCE_STATE_PRESENT;
    barrier.Transition.StateAfter = D3D12_RESOURCE_STATE_RENDER_TARGET;

    m_commandList->ResourceBarrier(1, &barrier);

    D3D12_VIEWPORT viewport;
    viewport.TopLeftX = 0.0f;
    viewport.TopLeftY = 0.0f;
    viewport.Width = static_cast<float>(m_clientWidth);
    viewport.Height = static_cast<float>(m_clientHeight);
    viewport.MinDepth = 0.0f;
    viewport.MaxDepth = 1.0f;
    m_commandList->RSSetViewports(1, &viewport);

    tagRECT scissorRect;
    scissorRect.left = 0;
    scissorRect.top = 0;
    scissorRect.right = m_clientWidth / 2;
    scissorRect.bottom = m_clientHeight / 2;
    m_commandList->RSSetScissorRects(1, &scissorRect);

    FLOAT clearColor[] = {1.0f, 1.0f, 0.0f, 1.0f};
    m_commandList->ClearRenderTargetView(GetBackBufferView(), clearColor, 0,
                                         nullptr);
    m_commandList->ClearDepthStencilView(
        GetDepthStencilView(), D3D12_CLEAR_FLAG_DEPTH, 1.0f, 0, 0, nullptr);

    m_commandList->OMSetRenderTargets(1, &backBufferView, true,
                                      &depthStencilView);

    D3D12_RESOURCE_BARRIER barrier2;
    barrier2.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    barrier2.Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
    barrier2.Transition.pResource = m_swapchainBuffers[m_swapchainIndex];
    barrier2.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
    barrier2.Transition.StateBefore = D3D12_RESOURCE_STATE_RENDER_TARGET;
    barrier2.Transition.StateAfter = D3D12_RESOURCE_STATE_PRESENT;

    m_commandList->ResourceBarrier(1, &barrier2);
    m_commandList->Close();

    ID3D12CommandList* commands[] = {m_commandList};
    m_commandQueue->ExecuteCommandLists(1, commands);

    HR_CHECK(m_swapChain->Present(0, 0));
    m_swapchainIndex = (m_swapchainIndex + 1) % SWAPCHAIN_LENGTH;

    FlushCommandQueue();
}

D3D12_CPU_DESCRIPTOR_HANDLE DX12Renderer::GetBackBufferView() const
{
    const D3D12_CPU_DESCRIPTOR_HANDLE handleStart =
        m_rtvHeap->GetCPUDescriptorHandleForHeapStart();
    return D3D12_CPU_DESCRIPTOR_HANDLE{
        handleStart.ptr + SIZE_T(m_swapchainIndex) * m_rtvDescriptorSize};
}

D3D12_CPU_DESCRIPTOR_HANDLE DX12Renderer::GetDepthStencilView() const
{
    return m_dsvHeap->GetCPUDescriptorHandleForHeapStart();
}

void DX12Renderer::FlushCommandQueue()
{
    m_currentFence++;

    HR_CHECK(m_commandQueue->Signal(m_fence, m_currentFence));

    if (m_fence->GetCompletedValue() < m_currentFence)
    {
        const HANDLE eventHandle =
            CreateEventEx(nullptr, nullptr, 0, EVENT_ALL_ACCESS);

        m_fence->SetEventOnCompletion(m_currentFence, eventHandle);

        WaitForSingleObject(eventHandle, INFINITE);
        CloseHandle(eventHandle);
    }
}
