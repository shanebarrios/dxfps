#include "TempBuffer.h"
#include "DX12Renderer.h"
#include "DX12Utils.h"
#include "Utility.h"
#include "Win32Common.h"

namespace DX12
{
void TempBuffer::Init(usize size)
{
    mSize = size;
    ID3D12Device* device = Renderer::Get().GetDevice();
    const auto heapProps = Utils::HeapProperties(D3D12_HEAP_TYPE_UPLOAD);
    const auto resourceDesc = Utils::BufferResourceDesc(size);
    for (usize i = 0; i < FramesInFlight; i++)
    {
        HR_CHECK(device->CreateCommittedResource(
            &heapProps, D3D12_HEAP_FLAG_NONE, &resourceDesc,
            D3D12_RESOURCE_STATE_GENERIC_READ, nullptr,
            IID_PPV_ARGS(&mBuffers[i])));
        mBuffers[i]->Map(0, nullptr, reinterpret_cast<void**>(&mCpuMem[i]));
        mGpuMem[i] = mBuffers[i]->GetGPUVirtualAddress();
    }
}

void TempBuffer::Shutdown()
{
    for (usize i = 0; i < FramesInFlight; i++)
    {
        mBuffers[i]->Unmap(0, nullptr);
        mBuffers[i]->Release();
    }
}

TempBuffer::Mem TempBuffer::Alloc(usize size, usize align)
{
    const usize alignedStart = AlignUp(mUsed, align);
    const usize alignedSize = AlignUp(size, align);
    const usize frameIndex = Renderer::Get().GetFrameIndex();
    ASSERT(alignedStart + alignedSize <= mSize);

    mUsed = alignedStart + alignedSize;
    return TempBuffer::Mem{.resource = mBuffers[frameIndex],
                           .resourceOffset = alignedStart,
                           .cpuMem = mCpuMem[frameIndex] + alignedStart,
                           .gpuMem = mGpuMem[frameIndex] + alignedStart};
}

void TempBuffer::EndFrame()
{
    mUsed = 0;
}
} // namespace DX12
