#pragma once

#include "Common.h"
#include "DX12Common.h"

namespace DX12
{
class DescriptorHeap
{
  public:
    void Init(D3D12_DESCRIPTOR_HEAP_TYPE type, usize numDescriptors,
              bool32 shaderVisible, const WCHAR* name);

    void Free();

    D3D12_CPU_DESCRIPTOR_HANDLE GetHandleCpu(usize index) const;

    D3D12_GPU_DESCRIPTOR_HANDLE GetHandleGpu(usize index) const;

    ID3D12DescriptorHeap* Get() { return mHeap; }

    usize GetNumDescriptors() const { return mNumDescriptors; }

    operator ID3D12DescriptorHeap*() { return mHeap; }

  private:
    ID3D12DescriptorHeap* mHeap;
    D3D12_DESCRIPTOR_HEAP_DESC mDesc;
    D3D12_CPU_DESCRIPTOR_HANDLE mCpuStart;
    D3D12_GPU_DESCRIPTOR_HANDLE mGpuStart;
    usize mNumDescriptors;
    usize mIncrementSize;
};
} // namespace DX12
