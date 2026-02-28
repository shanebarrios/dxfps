#pragma once

#include "DescriptorHeap.h"
#include "DX12Common.h"

namespace DX12
{
using DescriptorIndex = u32;
class ResourceHeap
{
  public:
    void Init(u32 numDescriptors);

    void Shutdown();

    DescriptorIndex AllocateDynamicDescriptor();

    DescriptorIndex AllocateBindlessDescriptor();

    void FreeBindlessDescriptor(DescriptorIndex index);

    D3D12_CPU_DESCRIPTOR_HANDLE GetCpuHandleForIndex(
        DescriptorIndex index) const
    {
        return mHeap.GetHandleCpu(index);
    }

    D3D12_GPU_DESCRIPTOR_HANDLE GetGpuHandleForIndex(
        DescriptorIndex index) const
    {
        return mHeap.GetHandleGpu(index);
    }

    ID3D12DescriptorHeap* GetDescriptorHeap() { return mHeap.Get(); }

  private:
    DescriptorHeap mHeap;

    // Bindless
    DescriptorIndex* mBindlessFreeList;
    u32 mBindlessFreeCount;
    // Dynamic
    DescriptorIndex mDynamicIndexCur;

    u32 mHalfCount;
};
} // namespace DX12
