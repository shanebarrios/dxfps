#pragma once

#include "Core/Common.h"
#include "Core/Memory.h"
#include "Graphics/DX12Common.h"
#include "Lib/Array.h"
#include "Lib/Math.h"
#include "Lib/Span.h"
#include "Lib/StaticArr.h"

namespace D3D12MA
{
class Allocation;
}

namespace Graphics
{
inline constexpr usize SampleCount = 4;
inline constexpr usize SwapchainLength = 2;
inline constexpr usize FramesInFlight = 3;
inline constexpr usize StaticVertexSize = 4_MB;
inline constexpr usize StaticIndexSize = 1_MB;
inline constexpr usize TempBufferSize = 1_MB;
inline constexpr usize UploadBufferSize = 512_MB;
inline constexpr usize StaticConstantBufferSize = 1_MB;
inline constexpr u32 ResourceDescriptorHeapSize = 512;
inline constexpr u32 MaxDescriptorSets = 4;
inline constexpr u32 MaxDescriptorBindings = 8;

template <typename T> constexpr T BitFlag(T bit)
{
    return (T(1) << bit);
}

enum BufferViewFlags
{
    BufferView_None = BitFlag(0),
    BufferView_Cbv = BitFlag(1),
    BufferView_Srv = BitFlag(2),
    BufferView_Uav = BitFlag(3)
};

enum TextureViewFlags
{
    TextureView_None = BitFlag(0),
    TextureView_Rtv = BitFlag(1),
    TextureView_Dsv = BitFlag(2),
    TextureView_Srv = BitFlag(3),
    TextureView_Uav = BitFlag(4)
};

enum class BufferAccess
{
    GPULocal,
    Upload
};

enum class GPUResourceType
{
    Buffer,
    Texture
};

enum class ShaderType
{
    Vertex,
    Pixel
};

enum class PipelineType
{
    Graphics
};

struct BufferDesc
{
    usize size;
    usize stride;
    BufferViewFlags viewFlags;
    BufferAccess access;
};

struct TextureDesc
{
    D3D12_RESOURCE_DESC resourceDesc;
    TextureViewFlags viewFlags;
};

using DescriptorIndex = u32;

inline constexpr DescriptorIndex InvalidDescriptorIndex = static_cast<u32>(-1);

struct Descriptor
{
    D3D12_CPU_DESCRIPTOR_HANDLE handleCpu;
    D3D12_GPU_DESCRIPTOR_HANDLE handleGpu;
    DescriptorIndex index;
};

struct DescriptorAllocation
{
    Descriptor baseDescriptor;
    u32 descriptorCount;
};

struct GPUResource
{
    GPUResourceType type;
    D3D12_RESOURCE_DESC desc;
    D3D12_GPU_VIRTUAL_ADDRESS gpuAddress;
    D3D12_RESOURCE_STATES state;

    D3D12MA::Allocation* allocation;
    ID3D12Resource* resource;
    usize resourceOffset;
    usize resourceSize;
};

struct GPUBuffer : public GPUResource
{
    u8* mapped;
    usize stride;
    Descriptor cbvDescriptor;
    Descriptor srvDescriptor;
    Descriptor uavDescriptor;
};

struct Texture : public GPUResource
{
    Descriptor rtvDescriptor;
    Descriptor dsvDescriptor;
    Descriptor srvDescriptor;
    Descriptor uavDescriptor;
};

struct DescriptorBinding
{
    u32 index;
    GPUResource* resource;
    bool isRoot;
};

class DescriptorSet
{
  public:
    void SetCbvBinding(GPUBuffer* buf);

    void SetSrvBinding(const DescriptorBinding& binding);

    void SetUavBinding(const DescriptorBinding& binding);

    const GPUBuffer* GetCbvBinding() const { return mCbvBinding; }

    Span<const DescriptorBinding> GetSrvBindings() const
    {
        return mSrvBindings;
    }

    Span<const DescriptorBinding> GetUavBindings() const
    {
        return mUavBindings;
    }

  private:
    GPUBuffer* mCbvBinding = nullptr;
    StaticArr<DescriptorBinding, MaxDescriptorBindings> mSrvBindings = {};
    StaticArr<DescriptorBinding, MaxDescriptorBindings> mUavBindings = {};
    u32 mNumSrvBindings = 0;
    u32 mNumUavBindings = 0;
};

struct DescriptorSetLayout
{
    StaticArr<DescriptorSet, MaxDescriptorSets> sets;
};

struct Shader
{
    ShaderType type;
    void* code;
    usize codeSize;
};

struct GraphicsPipelineDesc
{
    Shader vertexShader;
    Shader pixelShader;
    D3D12_RASTERIZER_DESC rasterizerDesc;
    D3D12_BLEND_DESC blendDesc;
    D3D12_DEPTH_STENCIL_DESC depthStencilDesc;
    DXGI_FORMAT renderTargetFormats[D3D12_SIMULTANEOUS_RENDER_TARGET_COUNT];
    u32 numRenderTargets;
    DXGI_SAMPLE_DESC sampleDesc;
    D3D12_PRIMITIVE_TOPOLOGY_TYPE topology;
};

struct Pipeline
{
    PipelineType type;
    ID3D12PipelineState* pipeline;
    ID3D12RootSignature* rootSignature;
};

struct Queue
{
    ID3D12CommandQueue* queue;
    ID3D12Fence* fence;
    HANDLE fenceEventHandle;
    u64 fenceValue;
};

struct Viewport
{
    Math::Rect rect;
    float minDepth;
    float maxDepth;
};

struct RGBA32F
{
    float r;
    float g;
    float b;
    float a;
};

struct GraphicsContext
{
    ID3D12GraphicsCommandList* cmdList;
    Array<ID3D12CommandAllocator*, FramesInFlight> cmdAllocators;

    void Shutdown();

    void Reset();

    void InsertBarrier(GPUResource* resource, D3D12_RESOURCE_STATES newState);

    void SetViewports(Span<const Viewport> viewports);
    void SetScissorRects(Span<const Math::RectInt> rects);
    void SetRenderTargets(Span<Texture* const> renderTargets,
                          const Texture* depthStencil);
    void SetPipeline(const Pipeline* pipeline);
    void SetTopology(D3D_PRIMITIVE_TOPOLOGY topology);
    void SetIndexBuffer(const GPUBuffer* buffer);

    void SetConstantBuffer(u32 slot, const GPUBuffer* buf, usize offset);
    void SetPushConstants(u32 slot, const void* data, usize size, usize offset);

    void ClearRenderTarget(const Texture* tex, const RGBA32F& color);
    void ClearDepthStencil(const Texture* tex, float depth, u8 stencil);

    void DrawIndexedInstanced(usize indexCount, usize instanceCount,
                              usize startIndex, usize startVertex,
                              usize startInstance);
};

} // namespace Graphics
