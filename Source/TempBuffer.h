#pragma once

#include "Common.h"
#include "DX12Common.h"

namespace DX12
{

class TempBuffer
{
  public:
    struct Mem
    {
        ID3D12Resource* resource;
        usize resourceOffset;
        u8* cpuMem;
        u64 gpuMem;
    };

    void Init(usize size);

    void Shutdown();

    TempBuffer::Mem Alloc(usize size, usize align);

    void EndFrame();

  private:
    ID3D12Resource* mBuffers[FramesInFlight]{};
    u8* mCpuMem[FramesInFlight]{};
    u64 mGpuMem[FramesInFlight]{};
    usize mUsed = 0;
    usize mSize = 0;
};
} // namespace DX12
