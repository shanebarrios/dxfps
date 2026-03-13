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

    void Init();
    void Shutdown();

    void BeginFrame();
    void EndFrame();
    void Present();

    ID3D12Device* GetNativeDevice() { return mDevice; }
    UploadBuffer& GetUploadBuffer() { return mUploadBuffer; }

    void WaitIdle();

    void ResizeDrawWindow(int width, int height);

    ID3D12CommandList* CreateGraphicsContext();

    Texture& GetBackbuffer() { return mSwapchainBuffers[mSwapchainIndex]; }

    PipelineState CreateGraphicsPipeline(
        const GraphicsPipelineDesc& desc,
        const DescriptorSetLayout& descriptorLayout);
    Texture* CreateTexture(const TextureDesc& desc, const void* data);
    GPUBuffer* CreateBuffer(const BufferDesc& desc);

    void SubmitWork();

  private:
    void InitContext();
    void InitQueues();
    void InitSwapchain();
    void InitDescriptorHeaps();
    void InitBackbuffers();
    void InitDataBuffers();
    void InitDepthStencilBuffer();
    void InitFrameResources();
    void InitDefaultRootSignature();

  private:
#ifdef _DEBUG
    ID3D12Debug1* mDebugController;
#endif
    IDXGIFactory7* mDxgiFactory;
    ID3D12Device* mDevice;
    IDXGISwapChain4* mSwapChain;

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
