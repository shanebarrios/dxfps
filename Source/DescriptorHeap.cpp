#include "DescriptorHeap.h"
#include "Win32Common.h"

void DescriptorHeap::Init(ID3D12Device* device, D3D12_DESCRIPTOR_HEAP_TYPE type,
                          UINT numDescriptors, bool32 shaderVisible)
{
    mDesc = D3D12_DESCRIPTOR_HEAP_DESC{
        .Type = type,
        .NumDescriptors = numDescriptors,
        .Flags = shaderVisible ? D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE
                               : D3D12_DESCRIPTOR_HEAP_FLAG_NONE,
        .NodeMask = 0};
    HR_CHECK(device->CreateDescriptorHeap(&mDesc, IID_PPV_ARGS(&mHeap)));

    mIncrementSize = device->GetDescriptorHandleIncrementSize(type);

    mCpuStart = mHeap->GetCPUDescriptorHandleForHeapStart();
    if (shaderVisible)
        mGpuStart = mHeap->GetGPUDescriptorHandleForHeapStart();
    mGpuStart = shaderVisible ? mHeap->GetGPUDescriptorHandleForHeapStart()
                              : D3D12_GPU_DESCRIPTOR_HANDLE{};
}

void DescriptorHeap::Free()
{
    mHeap->Release();
}

D3D12_CPU_DESCRIPTOR_HANDLE DescriptorHeap::GetHandleCpu(UINT index) const
{
    ASSERT(index < mDesc.NumDescriptors);
    return D3D12_CPU_DESCRIPTOR_HANDLE{.ptr = mCpuStart.ptr +
                                              mIncrementSize * index};
}

D3D12_GPU_DESCRIPTOR_HANDLE DescriptorHeap::GetHandleGpu(UINT index) const
{
    ASSERT(index < mDesc.NumDescriptors &&
           mDesc.Flags & D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE);
    return D3D12_GPU_DESCRIPTOR_HANDLE{.ptr = mGpuStart.ptr +
                                              mIncrementSize * index};
}
