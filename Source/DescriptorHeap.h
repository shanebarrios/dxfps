#pragma once

#include "Common.h"
#include <d3d12.h>

class DescriptorHeap
{
  public:
    DescriptorHeap() = default;

    void Init(ID3D12Device* device, D3D12_DESCRIPTOR_HEAP_TYPE type,
              UINT numDescriptors, bool32 shaderVisible);

    void Free();

    D3D12_CPU_DESCRIPTOR_HANDLE GetHandleCpu(UINT index) const;

    D3D12_GPU_DESCRIPTOR_HANDLE GetHandleGpu(UINT index) const;

    ID3D12DescriptorHeap* Get() { return mHeap; }

    operator ID3D12DescriptorHeap*() { return mHeap; }

  private:
    ID3D12DescriptorHeap* mHeap;
    D3D12_DESCRIPTOR_HEAP_DESC mDesc;
    D3D12_CPU_DESCRIPTOR_HANDLE mCpuStart;
    D3D12_GPU_DESCRIPTOR_HANDLE mGpuStart;
    UINT mIncrementSize;
};
