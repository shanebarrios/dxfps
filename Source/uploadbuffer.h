#pragma once

#include "Common.h"

struct ID3D12Device;
struct ID3D12Resource;

class UploadBuffer
{
  public:
    UploadBuffer() = default;

    void Init(ID3D12Device* device, usize size);

    void Free();

    void Copy(usize offset, usize size, const void* data);

    u64 GetGPUAddress() const;

  private:
    ID3D12Resource* mResource;
    void* mMapped;
    usize mSize;
};
