#pragma once

#include "Array.h"
#include "Common.h"
#include "DX12Common.h"
#include "Memory.h"
#include "Span.h"
#include "StaticArr.h"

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

enum BufferUsageFlags
{
    BufferAccess_GpuLocal = BitFlag(0),
    BufferAccess_Upload = BitFlag(1)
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
    BufferUsageFlags accessFlags;
};

struct TextureDesc
{
    D3D12_RESOURCE_DESC resourceDesc;
    TextureViewFlags viewFlags;
};

using DescriptorIndex = i32;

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
    void* code;
    usize codeSize;
    ShaderType type;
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

struct RootSignatureMap
{
    i32 cbvMapping[MaxDescriptorSets];
    i32 tableMapping[MaxDescriptorSets];
};

struct PipelineState
{
    ID3D12PipelineState* pipeline;
    ID3D12RootSignature* rootSignature;
    RootSignatureMap rootSigMap;
    PipelineType type;
};

struct Queue
{
    ID3D12CommandQueue* queue;
    ID3D12Fence* fence;
    HANDLE fenceEventHandle;
    u64 fenceValue;
};

} // namespace Graphics
