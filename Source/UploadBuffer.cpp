#include "UploadBuffer.h"
#include "Win32Common.h"
#include "DX12Utils.h"

void UploadBuffer::Init(ID3D12Device* device, usize size)
{
    mDevice = device;
}
