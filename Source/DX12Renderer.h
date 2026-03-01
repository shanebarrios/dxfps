#pragma once

#include "Array.h"
#include "DX12Common.h"
#include "DescriptorHeap.h"
#include "RenderCommon.h"
#include "ResourceHeap.h"
#include "TempBuffer.h"
#include "UploadBuffer.h"
#include <dxgi1_6.h>

class Window;
class Scene;

struct Renderable;
class Camera;
class Timer;

namespace DX12
{

struct FrameResource
{
    ID3D12CommandAllocator* cmdAllocator = nullptr;
    LinearConstantBuffer constantBuffer = {};
    u64 fenceValue = 0;
};

class Renderer
{
  public:
    static Renderer& Get()
    {
        extern Renderer gRenderSystem;
        return gRenderSystem;
    }

    void Init();

    void Shutdown();

    void ResizeDrawWindow(int width, int height);

    void Render(const Scene& scene, const Timer& gameTimer);

    MeshGeometry AllocStaticGeometry(const CPUGeometry& geometry);

    MaterialHandle AllocStaticMaterial(const Material& material);

    void FinishUploads();

    ID3D12Device* GetDevice() { return mDevice; }

    UploadBuffer& GetUploadBuffer() { return mUploadBuffer; }

    ID3D12CommandQueue* GetGraphicsQueue() { return mCmdQueue; }

    ResourceHeap& GetResourceHeap() { return mResourceHeap; }

    usize GetFrameIndex() const { return mFrameIndex; }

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

    void InitPipeline();

    void BeginFrame(const Scene& scene, const Timer& gameTimer);

    void Draw(const Renderable* objects, usize objectCount);

    void EndFrame();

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
    Array<ID3D12Resource*, SwapchainLength> mSwapchainBuffers;
    ID3D12Resource* mDepthStencilBuffer;
    ID3D12RootSignature* mRootSignature;
    ID3D12PipelineState* mOpaquePipelineState;
    ID3D12PipelineState* mTransparentPipelineState;

    UploadBuffer mUploadBuffer;
    LinearConstantBuffer mStaticConstantBuffer;
    DescriptorHeap mRtvHeap;
    DescriptorHeap mDsvHeap;
    ResourceHeap mResourceHeap;

    DescriptorIndex mFrameDescriptorIndex;

    ID3D12Resource* mVertexBuffer;
    ID3D12Resource* mIndexBuffer;
    usize mVertexBegin;
    usize mIndexBegin;

    FrameResource mFrameResources[FramesInFlight];

    HANDLE mFenceCompleteHandle;

    UINT mMsaaQuality;
    u32 mRenderWidth;
    u32 mRenderHeight;

    usize mSwapchainIndex;
    usize mFrameIndex;
    u64 mCurrentFence;
};
} // namespace DX12

inline DX12::Renderer gRenderSystem;
