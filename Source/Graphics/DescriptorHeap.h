#pragma once

#include "Lib/Types.h"
#include "Graphics/Graphics.h"

namespace Graphics
{
class DescriptorHeap
{
  public:
    void Init(ID3D12Device* device, D3D12_DESCRIPTOR_HEAP_TYPE type,
              u32 numDescriptors, bool32 shaderVisible);
    void Free();

    void SetName(const wchar_t* name);

    D3D12_CPU_DESCRIPTOR_HANDLE GetCpuHandleStart() const
    {
        return mHeapStart.handleCpu;
    }
    D3D12_GPU_DESCRIPTOR_HANDLE GetGpuHandleStart() const
    {
        return mHeapStart.handleGpu;
    }

    ID3D12DescriptorHeap* GetNativeHeap() { return mHeap; }
    u32 GetNumDescriptors() const { return mNumDescriptors; }

    Descriptor GetDescriptorForIndex(DescriptorIndex index) const;

  protected:
    ID3D12DescriptorHeap* mHeap;
    D3D12_DESCRIPTOR_HEAP_DESC mDesc;
    Descriptor mHeapStart;
    u32 mNumDescriptors;
    u32 mIncrementSize;
    bool32 mShaderVisible;
};

class StagingDescriptorHeap : public DescriptorHeap
{
  public:
    void Init(ID3D12Device* device, D3D12_DESCRIPTOR_HEAP_TYPE type,
              u32 numDescriptors);

    Descriptor AllocDescriptor();
    void FreeDescriptor(const Descriptor& descriptor);

  private:
    DescriptorIndex* mFreeList;
    u32 mFreeCount;
};

class PassDescriptorHeap : public DescriptorHeap
{
  public:
    void Init(ID3D12Device* device, D3D12_DESCRIPTOR_HEAP_TYPE type,
              u32 reserveCount, u32 tempCount);

    DescriptorAllocation AllocDescriptorRange(u32 count);
    void Reset();

    Descriptor AllocReservedDescriptor();
    void FreeReservedDescriptor(Descriptor descriptor);
    void FreeReservedDescriptor(D3D12_CPU_DESCRIPTOR_HANDLE cpu,
                                D3D12_GPU_DESCRIPTOR_HANDLE gpu);

  private:
    DescriptorIndex mCurIndex;
    DescriptorIndex* mFreeList;
    u32 mReserveCount;
    u32 mFreeCount;
};
} // namespace Graphics
