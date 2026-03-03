#pragma once

#include "Array.h"
#include "DX12Common.h"
#include "DescriptorHeap.h"
#include "Math.h"
#include "RenderCommon.h"
#include "ResourceHeap.h"
#include "Span.h"
#include "TempBuffer.h"
#include "Texture.h"
#include "UploadBuffer.h"
#include <dxgi1_6.h>

namespace DX12
{

struct FrameResource
{
    ID3D12CommandAllocator* cmdAllocator = nullptr;
    LinearConstantBuffer constantBuffer = {};
    u64 fenceValue = 0;
};

struct PipelineState
{
    ID3D12PipelineState* pipeline;
    ID3D12RootSignature* rootSignature;
};

class GraphicsDevice
{
  public:
    LinearConstantBuffer mStaticConstantBuffer;
    static GraphicsDevice& Get()
    {
        extern DX12::GraphicsDevice gGraphicsDevice;
        return gGraphicsDevice;
    }

    void Init();

    void Shutdown();

    MeshGeometry UploadMesh(Span<const Vertex> vertices,
                            Span<const u16> indices);

    ResourceHeap& GetResourceHeap() { return mResourceHeap; }

    ID3D12Device* GetNativeDevice() { return mDevice; }

    ID3D12CommandQueue* GetGraphicsQueue() { return mCmdQueue; }

    ID3D12GraphicsCommandList* BeginCommandList();

    void SubmitCommands();

    ID3D12Resource* GetBackbuffer()
    {
        return mSwapchainBuffers[mSwapchainIndex];
    }

    Texture* CreateTexture(const D3D12_RESOURCE_DESC& desc, const void* data);

    void FlushCommandQueue();

    void WaitForPreviousFrame();

    void ClearBackBuffer(ID3D12GraphicsCommandList* cmd,
                         const Math::Float4& color);

    void ClearDepthBuffer(ID3D12GraphicsCommandList* cmd, float value = 1.0f);

    D3D12_CPU_DESCRIPTOR_HANDLE GetBackBufferView()
    {
        return mRtvHeap.GetHandleCpu(mSwapchainIndex);
    }
    D3D12_CPU_DESCRIPTOR_HANDLE GetDepthStencilView()
    {
        return mDsvHeap.GetHandleCpu(0);
    }

    void ResizeDrawWindow(int width, int height);

    void FinishUploads();

    usize GetFrameIndex() const { return mFrameIndex; }

    PipelineState CreatePipeline(
        const D3D12_GRAPHICS_PIPELINE_STATE_DESC& desc);

    void BindPipeline(const PipelineState& pipeline,
                      ID3D12GraphicsCommandList* cmd);

    void BindDefaultVertexIndexBuffers(ID3D12GraphicsCommandList* cmd);

    void BindTempConstantBuffer(ID3D12GraphicsCommandList* cmdList,
                                const void* data, usize dataSize, u32 index);

    template <typename T>
    void BindTempConstantBuffer(ID3D12GraphicsCommandList* cmdList,
                                const T& val, u32 index)
    {
        BindTempConstantBuffer(cmdList, &val, sizeof(T), index);
    }

    u32 GetDisplayWidth() const { return mDisplayWidth; }
    u32 GetDisplayHeight() const { return mDisplayHeight; }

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
    ID3D12Fence* mFence;
    ID3D12CommandQueue* mCmdQueue;
    ID3D12CommandAllocator* mDirectCmdAlloc;
    ID3D12GraphicsCommandList* mCmdList;
    IDXGISwapChain4* mSwapChain;
    Array<ID3D12Resource*, SwapchainLength> mSwapchainBuffers;
    ID3D12Resource* mDepthStencilBuffer;

    ID3D12Resource* mVertexBuffer;
    ID3D12Resource* mIndexBuffer;

    usize mStaticVertexOffset;
    usize mStaticIndexOffset;

    UploadBuffer mUploadBuffer;

    DescriptorHeap mRtvHeap;
    DescriptorHeap mDsvHeap;
    ResourceHeap mResourceHeap;

    DescriptorIndex mFrameDescriptorIndex;

    FrameResource mFrameResources[FramesInFlight];

    HANDLE mFenceCompleteHandle;

    usize mSwapchainIndex;
    usize mFrameIndex;
    u64 mCurrentFence;

    u32 mDisplayWidth;
    u32 mDisplayHeight;
};

inline ID3D12Device* GetNativeDevice()
{
    return GraphicsDevice::Get().GetNativeDevice();
}
} // namespace DX12

inline DX12::GraphicsDevice gGraphicsDevice;
