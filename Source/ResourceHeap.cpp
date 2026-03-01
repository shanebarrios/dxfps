#include "ResourceHeap.h"
#include "Memory.h"

namespace DX12
{
void ResourceHeap::Init(u32 numDescriptors, const WCHAR* name)
{
    mHeap.Init(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, numDescriptors, true,
               name);
    mHalfCount = numDescriptors / 2;
    mBindlessFreeCount = mHalfCount;
    mBindlessFreeList = gPermanentAllocator.AllocateArr<u32>(mHalfCount);
    for (DescriptorIndex i = 0; i < mBindlessFreeCount; i++)
    {
        mBindlessFreeList[i] = mBindlessFreeCount - i - 1;
    }
    mDynamicIndexCur = 0;
}

void ResourceHeap::Shutdown()
{
    mHeap.Free();
}

DescriptorIndex ResourceHeap::AllocateDynamicDescriptor()
{
    const DescriptorIndex ret = mDynamicIndexCur + mHalfCount;
    mDynamicIndexCur = (mDynamicIndexCur + 1) % mHalfCount;
    return ret;
}

DescriptorIndex ResourceHeap::AllocateBindlessDescriptor()
{
    ASSERT(mBindlessFreeCount > 0);
    const DescriptorIndex idx = mBindlessFreeList[mBindlessFreeCount - 1];
    mBindlessFreeCount--;
    return idx;
}

void ResourceHeap::FreeBindlessDescriptor(DescriptorIndex index)
{
    ASSERT(mBindlessFreeCount < mHalfCount);
    mBindlessFreeList[mBindlessFreeCount++] = index;
}
} // namespace DX12
