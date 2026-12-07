#pragma once

#include "Core/Memory.h"
#include "Graphics/DX12Common.h"
#include "Lib/Array.h"
#include "Lib/Math.h"
#include "Lib/Span.h"
#include "Lib/StaticArr.h"
#include "Lib/Types.h"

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

enum BufferViewFlags : u32
{
    BufferView_None = BitFlag(0),
    BufferView_Cbv = BitFlag(1),
    BufferView_Srv = BitFlag(2),
    BufferView_Uav = BitFlag(3)
};

enum TextureViewFlags : u32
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
    Upload,
    GPUUpload,
    Readback
};

enum class GPUResourceType
{
    Buffer,
    Texture
};

enum class PipelineType
{
    Graphics,
    Compute
};

struct BufferDesc
{
    usize size;
    usize stride;
    BufferViewFlags viewFlags;
    BufferAccess access;
};

struct ClearValue
{
    enum Type
    {
        DepthStencil,
        Color
    };
    Type type;
    DXGI_FORMAT format;

    union {
        struct
        {
            float depth;
            u32 stencil;
        } depthStencil;
        struct
        {
            Float4 value;
        } color;
    };
};

struct TextureDesc
{
    D3D12_RESOURCE_DESC resourceDesc;
    u32 viewFlags;
    Optional<ClearValue> optimizedClear;
    bool cubeMap =
        false; // HACK: Get rid of this once I remove DX12 specific resourceDesc
};

using DescriptorIndex = u32;

inline constexpr DescriptorIndex InvalidDescriptorIndex = static_cast<u32>(-1);

struct Descriptor
{
    D3D12_CPU_DESCRIPTOR_HANDLE handleCpu;
    D3D12_GPU_DESCRIPTOR_HANDLE handleGpu;
    DescriptorIndex index;

    explicit constexpr operator bool() const { return IsValid(); }
    constexpr bool operator!() const { return !IsValid(); }

    constexpr bool IsValid() const { return handleCpu.ptr != 0; }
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

    Descriptor srvDescriptor;
    Descriptor uavDescriptor;

    bool HasSRV() const { return srvDescriptor.IsValid(); }
    bool HasUAV() const { return uavDescriptor.IsValid(); }

    DescriptorIndex GetSRVIndex() const { return srvDescriptor.index; }
    DescriptorIndex GetUAVIndex() const { return uavDescriptor.index; }
};

struct GPUBuffer : public GPUResource
{
    u8* mapped;
    usize stride;
    Descriptor cbvDescriptor;

    bool HasCBV() const { return cbvDescriptor.IsValid(); }

    DescriptorIndex GetCBVIndex() const { return cbvDescriptor.index; }
};

struct Texture : public GPUResource
{
    Descriptor rtvDescriptor;
    Descriptor dsvDescriptor;

    bool HasRTV() const { return rtvDescriptor.IsValid(); }
    bool HasDSV() const { return dsvDescriptor.IsValid(); }

    DescriptorIndex GetRTVIndex() const { return rtvDescriptor.index; }
    DescriptorIndex GetDSVIndex() const { return dsvDescriptor.index; }
};

struct Shader
{
    void* code;
    usize codeSize;
};

struct GraphicsPipelineDesc
{
    Shader vertexShader;
    Shader hullShader;
    Shader domainShader;
    Shader geomShader;
    Shader pixelShader;
    D3D12_RASTERIZER_DESC rasterizerDesc;
    D3D12_BLEND_DESC blendDesc;
    D3D12_DEPTH_STENCIL_DESC depthStencilDesc;
    DXGI_FORMAT renderTargetFormats[D3D12_SIMULTANEOUS_RENDER_TARGET_COUNT];
    DXGI_FORMAT depthStencilFormat;
    u32 numRenderTargets;
    DXGI_SAMPLE_DESC sampleDesc;
    D3D12_PRIMITIVE_TOPOLOGY_TYPE topology;
};

struct ComputePipelineDesc
{
    Shader computeShader;
};

struct Pipeline
{
    PipelineType type;
    ID3D12PipelineState* pipeline;
    ID3D12RootSignature* rootSignature;
};

struct Viewport
{
    Rect rect;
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

enum class ContextType
{
    Graphics,
    Compute
};

struct Context
{
    ContextType type;
    const Pipeline* activePipeline = nullptr;
    ID3D12RootSignature* activeGraphicsRootSig = nullptr;
    ID3D12RootSignature* activeComputeRootSig = nullptr;
    ID3D12GraphicsCommandList* cmdList = nullptr;
    Array<ID3D12CommandAllocator*, FramesInFlight> cmdAllocators{};
    StaticArr<D3D12_RESOURCE_BARRIER, 16> pendingBarriers{};

    void Shutdown();

    void Reset();

    void CopyResource(const GPUResource* dst, const GPUResource* src);

    void InsertBarrier(GPUResource* resource, D3D12_RESOURCE_STATES newState);

    void FlushBarriers();
};

struct GraphicsContext : public Context
{
    void SetViewports(Span<const Viewport> viewports);
    void SetScissorRects(Span<const RectInt> rects);
    void SetRenderTargets(Span<Texture* const> renderTargets,
                          const Texture* depthStencil);
    void SetRenderTargets(Span<Texture* const> renderTargets,
                          Descriptor depthStencil);
    void SetPipeline(const Pipeline* pipeline);
    void SetTopology(D3D_PRIMITIVE_TOPOLOGY topology);
    void SetIndexBuffer(const GPUBuffer* buffer, DXGI_FORMAT format,
                        usize offset = 0);

    void SetConstantBuffer(u32 slot, const GPUBuffer* buf, usize offset);
    void SetPushConstants(const void* data, usize size, usize offset);
    template <typename T> void SetPushConstants(const T& val)
    {
        SetPushConstants(&val, sizeof(val), 0);
    }

    void ClearRenderTarget(const Texture* tex, const RGBA32F& color);
    void ClearDepthStencil(const Texture* tex, float depth, u8 stencil);
    void ClearDepthStencil(Descriptor descriptor, float depth, u8 stencil);

    void DrawIndexedInstanced(usize indexCount, usize instanceCount,
                              usize startIndex, usize startVertex,
                              usize startInstance);
    void DrawInstanced(usize vertexCount, usize instanceCount,
                       usize startVertex, usize startInstance);

    void ResolveImage(const Texture* src, const Texture* dst);

    void Dispatch(u32 groupCountX, u32 groupCountY, u32 groupCountZ);
};

struct ComputeContext : public Context
{
    void SetPipeline(const Pipeline* pipeline);

    void Dispatch(u32 groupCountX, u32 groupCountY, u32 groupCountZ);

    void SetPushConstants(const void* data, usize size, usize offset);

    template <typename T> void SetPushConstants(const T& val)
    {
        SetPushConstants(&val, sizeof(val), 0);
    }
};

} // namespace Graphics
  //
namespace Gfx = Graphics;
