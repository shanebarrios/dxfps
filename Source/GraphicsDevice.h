#pragma once

#include "Array.h"
#include "DescriptorHeap.h"
#include "Graphics.h"
#include "UploadBuffer.h"
#include <dxgi1_6.h>

namespace Graphics
{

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

    void WaitIdle();

    void ResizeDrawWindow(int width, int height);

    Texture& GetBackbuffer() { return mSwapchainBuffers[mSwapchainIndex]; }

    Pipeline* CreateGraphicsPipeline(const GraphicsPipelineDesc& desc);
    Context* CreateGraphicsContext();
    Texture* CreateTexture(const TextureDesc& desc, const void* data);
    GPUBuffer* CreateBuffer(const BufferDesc& desc);

    // TODO
    void DestroyPipeline(Pipeline* pipeline) {}
    void DestroyContext(Context* context) {}
    void DestroyTexture(Texture* texture) {}
    void DestroyBuffer(GPUBuffer* buffer) {}

    void SubmitContext(Context& ctx);

  private:
    void InitContext();
    void InitQueues();
    void InitSwapchain();
    void InitDescriptorHeaps();
    void InitBackbuffers();
    void InitDataBuffers();
    void InitRootSignature();

    // TODO: Remove this, make it part of Queue class
    void FlushGraphicsQueue();

  private:
#ifdef _DEBUG
    ID3D12Debug1* mDebugController;
#endif
    IDXGIFactory7* mDxgiFactory;
    ID3D12Device* mDevice;
    IDXGISwapChain4* mSwapChain;

  public:
    // TODO:
    ID3D12RootSignature* mRootSignature;

  private:
    Queue mGraphicsQueue;

    UploadBuffer mUploadBuffer;
    Array<Texture, SwapchainLength> mSwapchainBuffers;

    StagingDescriptorHeap mRtvStagingHeap;
    StagingDescriptorHeap mDsvStagingHeap;
    StagingDescriptorHeap mSrvStagingHeap;

    Array<PassDescriptorHeap, FramesInFlight> mPassDescriptorHeaps;
    Array<u64, FramesInFlight> mFrameEndFences;

    usize mSwapchainIndex;
    usize mFrameIndex;

    u32 mDisplayWidth;
    u32 mDisplayHeight;
};

inline ID3D12Device* GetNativeDevice()
{
    return Device::Get().GetNativeDevice();
}
} // namespace Graphics

inline Graphics::Device gGraphicsDevice;
