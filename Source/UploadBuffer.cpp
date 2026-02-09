#include "UploadBuffer.h"
#include <d3d12.h>
#include "Win32Common.h"
#include "DX12Utils.h"

void UploadBuffer::Init(ID3D12Device* device, usize size)
{
    mSize = size;
    const D3D12_HEAP_PROPERTIES props =
        DX12Utils::HeapProperties(D3D12_HEAP_TYPE_UPLOAD);
    const D3D12_RESOURCE_DESC desc = DX12Utils::BufferResourceDesc(size);
    HR_CHECK(device->CreateCommittedResource(
        &props, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_GENERIC_READ,
        nullptr, IID_PPV_ARGS(&mResource)));
    HR_CHECK(mResource->Map(0, nullptr, &mMapped));
}

void UploadBuffer::Copy(usize offset, usize size, const void* data)
{
    ASSERT(offset + size <= mSize);
    memcpy(reinterpret_cast<u8*>(mMapped) + offset, data, size);
}

void UploadBuffer::Free()
{
    mResource->Unmap(0, nullptr);
    mResource->Release();
}

u64 UploadBuffer::GetGPUAddress() const
{
    return mResource->GetGPUVirtualAddress();
}
