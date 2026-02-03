#pragma once

#include <d3d12.h>
#include <dxgi1_6.h>

class Window;

class DX12Renderer
{
  public:
    static constexpr DXGI_FORMAT BACK_BUFFER_FORMAT =
        DXGI_FORMAT_R8G8B8A8_UNORM;
    static constexpr DXGI_FORMAT DEPTH_STENCIL_FORMAT =
        DXGI_FORMAT_D24_UNORM_S8_UINT;
    static constexpr UINT SAMPLE_COUNT = 4;
    static constexpr UINT SWAPCHAIN_LENGTH = 2;

    explicit DX12Renderer(const Window& window);
    DX12Renderer(const DX12Renderer&) = delete;
    DX12Renderer(DX12Renderer&&) = delete;
    ~DX12Renderer();

    DX12Renderer& operator=(const DX12Renderer&) = delete;
    DX12Renderer& operator=(DX12Renderer&&) = delete;

    void InitSwapchain(const Window& window);

    void Render();

  private:
    D3D12_CPU_DESCRIPTOR_HANDLE GetBackBufferView() const;

    D3D12_CPU_DESCRIPTOR_HANDLE GetDepthStencilView() const;

    void FlushCommandQueue();

  private:
    ID3D12Debug1* m_debugController = nullptr;
    IDXGIFactory7* m_dxgiFactory = nullptr;
    ID3D12Device* m_device = nullptr;
    ID3D12Fence* m_fence = nullptr;
    ID3D12CommandQueue* m_commandQueue = nullptr;
    ID3D12CommandAllocator* m_directCommandAlloc = nullptr;
    ID3D12GraphicsCommandList* m_commandList = nullptr;
    IDXGISwapChain4* m_swapChain = nullptr;
    ID3D12DescriptorHeap* m_rtvHeap = nullptr;
    ID3D12DescriptorHeap* m_dsvHeap = nullptr;
    ID3D12Resource* m_swapchainBuffers[SWAPCHAIN_LENGTH]{};
    ID3D12Resource* m_depthStencilBuffer = nullptr;

    UINT m_rtvDescriptorSize = 0;
    UINT m_dsvDescriptorSize = 0;
    UINT m_cbvSrvDescriptorSize = 0;
    UINT m_msaaQuality = 0;
    UINT m_clientWidth = 0;
    UINT m_clientHeight = 0;

    UINT m_swapchainIndex = 0;
    UINT m_currentFence = 0;
};
