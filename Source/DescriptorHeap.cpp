#include "DescriptorHeap.h"
#include "DX12Renderer.h"
#include "Win32Common.h"

namespace DX12
{
void DescriptorHeap::Init(D3D12_DESCRIPTOR_HEAP_TYPE type, usize numDescriptors,
                          bool32 shaderVisible, const WCHAR* name)
{
    mDesc = D3D12_DESCRIPTOR_HEAP_DESC{
        .Type = type,
        .NumDescriptors = static_cast<u32>(numDescriptors),
        .Flags = shaderVisible ? D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE
                               : D3D12_DESCRIPTOR_HEAP_FLAG_NONE,
        .NodeMask = 0};
    ID3D12Device* device = Renderer::Get().GetDevice();
    HR_CHECK(device->CreateDescriptorHeap(&mDesc, IID_PPV_ARGS(&mHeap)));
    mHeap->SetName(name);

    mIncrementSize = device->GetDescriptorHandleIncrementSize(type);

    mCpuStart = mHeap->GetCPUDescriptorHandleForHeapStart();
    if (shaderVisible)
        mGpuStart = mHeap->GetGPUDescriptorHandleForHeapStart();
    mGpuStart = shaderVisible ? mHeap->GetGPUDescriptorHandleForHeapStart()
                              : D3D12_GPU_DESCRIPTOR_HANDLE{};
    mNumDescriptors = numDescriptors;
}

void DescriptorHeap::Free()
{
    mHeap->Release();
}

D3D12_CPU_DESCRIPTOR_HANDLE DescriptorHeap::GetHandleCpu(usize index) const
{
    ASSERT(index < mDesc.NumDescriptors);
    return D3D12_CPU_DESCRIPTOR_HANDLE{.ptr = mCpuStart.ptr +
                                              mIncrementSize * index};
}

D3D12_GPU_DESCRIPTOR_HANDLE DescriptorHeap::GetHandleGpu(usize index) const
{
    ASSERT(index < mDesc.NumDescriptors &&
           mDesc.Flags & D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE);
    return D3D12_GPU_DESCRIPTOR_HANDLE{.ptr = mGpuStart.ptr +
                                              mIncrementSize * index};
}
} // namespace DX12
