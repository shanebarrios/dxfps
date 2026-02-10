#pragma once

#include "Common.h"
#include <d3d12.h>

struct ID3D12Device;
struct ID3D12Resource;

class UploadBuffer
{
  public:
    void Init(ID3D12Device* device, usize size);

    void Free();

    u8* SubAllocate(usize size, usize align);

    u8* GetBase() { return mDataBegin; }

    void Flush();

  private:
    ID3D12Device* mDevice;
    ID3D12Resource* mUploadHeap;
    ID3D12GraphicsCommandList* mCmdList;
    ID3D12CommandQueue* mCmdQueue;
    ID3D12CommandAllocator* mCmdAllocator;
    ID3D12Fence* mFence;

    u8* mDataCur;
    u8* mDataEnd;
    u8* mDataBegin;
    u64 mFenceValue;
    HANDLE mEventHandle;
};
