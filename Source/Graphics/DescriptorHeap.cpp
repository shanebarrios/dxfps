#include "Graphics/DescriptorHeap.h"
#include "Lib/Assert.h"
#include "Platform/Win32/Win32Common.h"

namespace Graphics
{
Descriptor DescriptorHeap::GetDescriptorForIndex(DescriptorIndex index) const
{
    return Descriptor{
        .handleCpu = D3D12_CPU_DESCRIPTOR_HANDLE{mHeapStart.handleCpu.ptr +
                                                 index * mIncrementSize},
        .handleGpu =
            mShaderVisible
                ? D3D12_GPU_DESCRIPTOR_HANDLE{mHeapStart.handleGpu.ptr +
                                              index * mIncrementSize}
                : D3D12_GPU_DESCRIPTOR_HANDLE{},
        .index = index

    };
}

void DescriptorHeap::Init(ID3D12Device* device, D3D12_DESCRIPTOR_HEAP_TYPE type,
                          u32 numDescriptors, bool32 shaderVisible)

{
    mDesc = D3D12_DESCRIPTOR_HEAP_DESC{
        .Type = type,
        .NumDescriptors = static_cast<u32>(numDescriptors),
        .Flags = shaderVisible ? D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE
                               : D3D12_DESCRIPTOR_HEAP_FLAG_NONE,
        .NodeMask = 0};
    HR_CHECK(device->CreateDescriptorHeap(&mDesc, IID_PPV_ARGS(&mHeap)));

    mIncrementSize = device->GetDescriptorHandleIncrementSize(type);
    mHeapStart = {.handleCpu = mHeap->GetCPUDescriptorHandleForHeapStart(),
                  .handleGpu = shaderVisible
                                   ? mHeap->GetGPUDescriptorHandleForHeapStart()
                                   : D3D12_GPU_DESCRIPTOR_HANDLE{},
                  .index = 0};

    mNumDescriptors = numDescriptors;
    mShaderVisible = shaderVisible;
}

void DescriptorHeap::SetName(const wchar_t* name)
{
    mHeap->SetName(name);
}

void DescriptorHeap::Free()
{
    mHeap->Release();
}

void StagingDescriptorHeap::Init(ID3D12Device* device,
                                 D3D12_DESCRIPTOR_HEAP_TYPE type,
                                 u32 numDescriptors)
{
    DescriptorHeap::Init(device, type, numDescriptors, false);
    mFreeCount = numDescriptors;
    mFreeList = new (AllocTag::Permanent) DescriptorIndex[mFreeCount];

    for (u32 i = 0; i < mFreeCount; i++)
    {
        mFreeList[i] = mFreeCount - i - 1;
    }
}

Descriptor StagingDescriptorHeap::AllocDescriptor()
{
    ASSERT(mFreeCount > 0);
    const DescriptorIndex idx = mFreeList[mFreeCount - 1];
    const Descriptor descriptor = GetDescriptorForIndex(idx);
    mFreeCount--;
    return descriptor;
}

void StagingDescriptorHeap::FreeDescriptor(const Descriptor& descriptor)
{
    ASSERT(mFreeCount < mNumDescriptors);
    mFreeList[mFreeCount++] = descriptor.index;
}

void PassDescriptorHeap::Init(ID3D12Device* device,
                              D3D12_DESCRIPTOR_HEAP_TYPE type, u32 reserveCount,
                              u32 tempCount)
{
    DescriptorHeap::Init(device, type, reserveCount + tempCount, true);
    mFreeCount = reserveCount;
    mFreeList = new (AllocTag::Permanent) DescriptorIndex[mFreeCount];

    for (u32 i = 0; i < mFreeCount; i++)
    {
        mFreeList[i] = mFreeCount - i - 1;
    }

    mCurIndex = reserveCount;
    mReserveCount = reserveCount;
}

DescriptorAllocation PassDescriptorHeap::AllocDescriptorRange(u32 count)
{
    if (mCurIndex + count >= mNumDescriptors)
    {
        mCurIndex = 0;
    }
    const DescriptorIndex idx = mCurIndex;
    mCurIndex += count;
    const Descriptor descriptorBase = GetDescriptorForIndex(idx);
    return {descriptorBase, count};
}

void PassDescriptorHeap::Reset()
{
    mCurIndex = mReserveCount;
}

Descriptor PassDescriptorHeap::AllocReservedDescriptor()
{
    ASSERT(mFreeCount > 0);
    const DescriptorIndex idx = mFreeList[mFreeCount - 1];
    mFreeCount--;
    return GetDescriptorForIndex(idx);
}

void PassDescriptorHeap::FreeReservedDescriptor(Descriptor descriptor)
{
    ASSERT(mFreeCount < mReserveCount);
    mFreeList[mFreeCount++] = descriptor.index;
}

void PassDescriptorHeap::FreeReservedDescriptor(D3D12_CPU_DESCRIPTOR_HANDLE cpu,
                                                [[maybe_unused]] D3D12_GPU_DESCRIPTOR_HANDLE gpu)
{
    ASSERT(cpu.ptr >= mHeapStart.handleCpu.ptr);

    const usize offset = cpu.ptr - mHeapStart.handleCpu.ptr;
    ASSERT(offset % mIncrementSize == 0);
    const DescriptorIndex idx = static_cast<u32>(offset) / mIncrementSize;
    ASSERT(idx < mReserveCount);

    const Descriptor descriptor = GetDescriptorForIndex(idx);
    ASSERT(descriptor.handleGpu.ptr == gpu.ptr);

    FreeReservedDescriptor(descriptor);
}

} // namespace Graphics
