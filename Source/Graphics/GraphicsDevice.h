#pragma once

#include "Graphics/DescriptorHeap.h"
#include "Graphics/Graphics.h"
#include "Graphics/UploadBuffer.h"
#include "Lib/Array.h"
#include "Lib/String.h"
#include <dxgi1_6.h>

struct ImGui_ImplDX12_InitInfo;

namespace D3D12MA
{
class Allocator;
} // namespace D3D12MA

namespace Graphics
{

enum class WaitType
{
    CPU,
    Graphics,
    Compute
};

enum class QueueType
{
    Graphics,
    Compute
};

struct Receipt
{
    QueueType queueType;
    u64 fenceValue;
};

struct Queue
{
    QueueType type;
    ID3D12CommandQueue* queue;
    ID3D12Fence* fence;
    HANDLE fenceEventHandle;
    u64 fenceValue;

    void Init(QueueType type);
    void Shutdown();

    void WaitForFenceCPU(u64 value);

    void WaitIdle();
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
    Queue& GetQueue(QueueType type);

    void WaitIdle();

    void ResizeDrawWindow(int width, int height);

    Texture& GetBackbuffer() { return mSwapchainBuffers[mSwapchainIndex]; }

    bool CreateGraphicsPipeline(const GraphicsPipelineDesc& desc,
                                Pipeline& pipeline);
    bool CreateComputePipeline(const ComputePipelineDesc& desc,
                               Pipeline& pipeline);

    bool CreateGraphicsContext(GraphicsContext& ctx);
    bool CreateComputeContext(ComputeContext& ctx);

    bool CreateTexture(const TextureDesc& desc, const void* data,
                       Texture& texture);
    bool CreateBuffer(const BufferDesc& desc, GPUBuffer& buffer);

    Descriptor CreateSRV(GPUBuffer& buffer, usize offset, usize size,
                         DXGI_FORMAT format);
    Descriptor CreateArrayDSV(Texture& texture, usize mip, usize firstIndex,
                              usize count, DXGI_FORMAT format);
    Descriptor CreateArrayUAV(Texture& texture, usize mip, usize firstIndex,
                              usize count, DXGI_FORMAT format);

    // TODO
    void DestroyPipeline(Pipeline& pipeline);
    void DestroyContext(Context& context);
    void DestroyTexture(Texture& texture);
    void DestroyBuffer(GPUBuffer& buffer);

    Receipt SubmitContext(Context* ctx);

    void WaitOnWork(const Receipt& receipt, WaitType type);

    ID3D12RootSignature* GetDefaultRootSignature() { return mRootSignature; }

    void ImGuiAllocSrv(ImGui_ImplDX12_InitInfo* info,
                              D3D12_CPU_DESCRIPTOR_HANDLE* outCpu,
                              D3D12_GPU_DESCRIPTOR_HANDLE* outGpu);

    void ImGuiFreeSrv(ImGui_ImplDX12_InitInfo* info,
                             D3D12_CPU_DESCRIPTOR_HANDLE cpu,
                             D3D12_GPU_DESCRIPTOR_HANDLE gpu);

  private:
    void InitContext();
    void InitQueues();
    void InitSwapchain();
    void InitDescriptorHeaps();
    void InitBackbuffers();
    void InitDataBuffers();
    void InitRootSignature();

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

    struct FrameFences
    {
        u64 graphics;
        u64 compute;
    };

    Array<FrameFences, FramesInFlight> mFrameEndFences;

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
