#include "Graphics/TempBuffer.h"
#include "Graphics/DX12Utils.h"
#include "Graphics/GraphicsDevice.h"
#include "Lib/Utility.h"
#include "Platform/Win32/Win32Common.h"

namespace Graphics
{
void LinearConstantBuffer::Init(usize size, const wchar_t* name)
{
    mSize = size;

    ID3D12Device* device = GetNativeDevice();
    const auto heapProps = DX12::Utils::HeapProperties(D3D12_HEAP_TYPE_UPLOAD);
    const auto resourceDesc = DX12::Utils::BufferResourceDesc(size);
    HR_CHECK(device->CreateCommittedResource(
        &heapProps, D3D12_HEAP_FLAG_NONE, &resourceDesc,
        D3D12_RESOURCE_STATE_GENERIC_READ, nullptr, IID_PPV_ARGS(&mResource)));
    if (name)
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
    const usize alignedStart = align == 0 ? mUsed : AlignUp(mUsed, align);
    ASSERT(alignedStart + size <= mSize);

    mUsed = alignedStart + size;
    return ConstantBufferMem{.resource = mResource,
                             .resourceOffset = alignedStart,
                             .cpuMem = mCpuMem + alignedStart,
                             .gpuMem = mGpuMem + alignedStart,
                             .size = size};
}

} // namespace Graphics
