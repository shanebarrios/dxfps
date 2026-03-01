#include "TempBuffer.h"
#include "DX12Renderer.h"
#include "DX12Utils.h"
#include "Utility.h"
#include "Win32Common.h"

namespace DX12
{
void LinearConstantBuffer::Init(usize size, const wchar_t* name)
{
    mSize = size;
    ID3D12Device* device = Renderer::Get().GetDevice();
    const auto heapProps = Utils::HeapProperties(D3D12_HEAP_TYPE_UPLOAD);
    const auto resourceDesc = Utils::BufferResourceDesc(size);
    HR_CHECK(device->CreateCommittedResource(
        &heapProps, D3D12_HEAP_FLAG_NONE, &resourceDesc,
        D3D12_RESOURCE_STATE_GENERIC_READ, nullptr, IID_PPV_ARGS(&mResource)));
    mResource->SetName(name);
    mResource->Map(0, nullptr, reinterpret_cast<void**>(&mCpuMem));
    mGpuMem = mResource->GetGPUVirtualAddress();
}

void LinearConstantBuffer::Shutdown()
{
    mResource->Unmap(0, nullptr);
    mResource->Release();
}

ConstantBufferMem LinearConstantBuffer::Alloc(usize size, usize align)
{
    const usize alignedStart = AlignUp(mUsed, align);
    const usize alignedSize = AlignUp(size, align);
    ASSERT(alignedStart + alignedSize <= mSize);

    mUsed = alignedStart + alignedSize;
    return ConstantBufferMem{.resource = mResource,
                             .resourceOffset = alignedStart,
                             .cpuMem = mCpuMem + alignedStart,
                             .gpuMem = mGpuMem + alignedStart,
                             .size = alignedSize};
}

} // namespace DX12
