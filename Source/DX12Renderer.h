#pragma once

#include <d3d12.h>
#include <dxgi1_6.h>
#include "UploadBuffer.h"
#include "DescriptorHeap.h"
#include "Math.h"

class Window;
class Scene;

struct FrameResource
{
    ID3D12CommandAllocator* cmdListAlloc;
    UINT fenceValue;
    UINT constantBufOffset;

    void Init(ID3D12Device* device, UINT constantBufOffset);
    void Free();
};

struct Mesh
{
    UINT vertexBegin;
    UINT indexBegin;
    UINT indexCount;
};

struct RenderItem
{
    Mat4f transform;
    int dirtyFrameCount;
    UINT objectCBIndex;
    Mesh* mesh;
};

class DX12Renderer
{
  public:
    static constexpr DXGI_FORMAT BACK_BUFFER_FORMAT =
        DXGI_FORMAT_R8G8B8A8_UNORM;
    static constexpr DXGI_FORMAT DEPTH_STENCIL_FORMAT =
        DXGI_FORMAT_D24_UNORM_S8_UINT;
    static constexpr UINT SAMPLE_COUNT = 4;
    static constexpr UINT SWAPCHAIN_LENGTH = 2;
    static constexpr UINT FRAMES_IN_FLIGHT = 3;

    void Init();

    void Shutdown();

    void ResizeDrawWindow(int width, int height);

    void Render(const Scene& scene);

  private:
    D3D12_CPU_DESCRIPTOR_HANDLE GetBackBufferView() const;

    D3D12_CPU_DESCRIPTOR_HANDLE GetDepthStencilView() const;

    void FlushCommandQueue();

    void InitContext();

    void InitQueues();

    void InitSwapchain();

    void InitDescriptorHeaps();

    void InitDataBuffers();

    void InitBackbuffers();

    void InitDepthStencilBuffer();

    void InitFrameResources();

    void InitViews();

    void InitPipeline();

    void UploadInitial();

  private:
#ifdef _DEBUG
    ID3D12Debug1* mDebugController;
#endif
    IDXGIFactory7* mDxgiFactory;
    ID3D12Device* mDevice;
    ID3D12Fence* mFence;
    ID3D12CommandQueue* mCmdQueue;
    ID3D12CommandAllocator* mDirectCmdAlloc;
    ID3D12GraphicsCommandList* mCmdList;
    IDXGISwapChain4* mSwapChain;
    ID3D12Resource* mSwapchainBuffers[SWAPCHAIN_LENGTH];
    ID3D12Resource* mDepthStencilBuffer;
    ID3D12Resource* mVertexBuffer;
    ID3D12Resource* mIndexBuffer;
    ID3D12RootSignature* mRootSignature;
    ID3D12PipelineState* mPipelineState;

    UploadBuffer mConstantBuffer;
    FrameResource mFrameResources[FRAMES_IN_FLIGHT];
    DescriptorHeap mRtvHeap;
    DescriptorHeap mDsvHeap;
    DescriptorHeap mCbvHeap;

    HANDLE mFenceCompleteHandle;

    UINT mMsaaQuality;
    UINT mRenderWidth;
    UINT mRenderHeight;

    UINT mSwapchainIndex;
    UINT mFrameResourceIndex;
    UINT mCurrentFence;
};
