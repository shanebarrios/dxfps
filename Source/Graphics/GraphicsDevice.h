#pragma once

#include "Graphics/DescriptorHeap.h"
#include "Graphics/Graphics.h"
#include "Graphics/UploadBuffer.h"
#include "Lib/Array.h"
#include "Lib/String.h"
#include <dxgi1_6.h>

namespace D3D12MA
{
class Allocator;
}

namespace Graphics
{

struct Receipt
{
    QueueType queueType;
    u64 fenceValue;
};

enum class WaitType
{
    CPU,
    Graphics,
    Compute
};

class Device
{
  public:
    static Device& Get()
    {
        extern Graphics::Device gGraphicsDevice;
        return gGraphicsDevice;
    }

    usize GetFrameIndex() const { return mFrameIndex; }
    u32 GetDisplayWidth() const { return mDisplayWidth; }
    u32 GetDisplayHeight() const { return mDisplayHeight; }

    void Init();
    void Shutdown();

    void BeginFrame();
    void EndFrame();
    void Present();

    ID3D12Device* GetNativeDevice() { return mDevice; }
    UploadBuffer& GetUploadBuffer() { return mUploadBuffer; }
    PassDescriptorHeap& GetPassDescriptorHeap() { return mPassDescriptorHeap; }

    void WaitIdle();

    void ResizeDrawWindow(int width, int height);

    Texture* GetBackbuffer() { return &mSwapchainBuffers[mSwapchainIndex]; }

    Pipeline* CreateGraphicsPipeline(const GraphicsPipelineDesc& desc);
    Pipeline* CreateComputePipeline(const ComputePipelineDesc& desc);

    GraphicsContext* CreateGraphicsContext();
    ComputeContext* CreateComputeContext();

    Texture* CreateTexture(const TextureDesc& desc, const void* data);
    GPUBuffer* CreateBuffer(const BufferDesc& desc);

    // TODO
    void DestroyPipeline(Pipeline* pipeline);
    void DestroyContext(Context* context);
    void DestroyTexture(Texture* texture);
    void DestroyBuffer(GPUBuffer* buffer);

    Receipt SubmitContext(Context* ctx);

    void WaitOnWork(const Receipt& receipt, WaitType type);

    ID3D12RootSignature* GetDefaultRootSignature() { return mRootSignature; }

  private:
    void InitContext();
    void InitQueues();
    void InitSwapchain();
    void InitDescriptorHeaps();
    void InitBackbuffers();
    void InitDataBuffers();
    void InitRootSignature();

    Queue& GetQueue(QueueType type);

    // TODO: Remove this, make it part of Queue class
    void FlushGraphicsQueue();

  private:
#ifdef _DEBUG
    ID3D12Debug3* mDebugController;
#endif
    IDXGIFactory7* mDxgiFactory;
    ID3D12Device* mDevice;
    IDXGIAdapter4* mAdapter;
    IDXGISwapChain4* mSwapChain;

  public:
    // TODO:
    ID3D12RootSignature* mRootSignature;

  private:
    Queue mGraphicsQueue;
    Queue mComputeQueue;

    D3D12MA::Allocator* mAllocator;

    UploadBuffer mUploadBuffer;
    Array<Texture, SwapchainLength> mSwapchainBuffers;

    StagingDescriptorHeap mRtvStagingHeap;
    StagingDescriptorHeap mDsvStagingHeap;
    StagingDescriptorHeap mSrvStagingHeap;
    PassDescriptorHeap mPassDescriptorHeap;

    Array<u64, FramesInFlight> mFrameEndFences;

    usize mSwapchainIndex;
    usize mFrameIndex;

    u32 mDisplayWidth;
    u32 mDisplayHeight;

    bool mTearingSupported;
};

inline ID3D12Device* GetNativeDevice()
{
    return Device::Get().GetNativeDevice();
}
} // namespace Graphics

inline Graphics::Device gGraphicsDevice;
