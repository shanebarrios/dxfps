#pragma once

#include "Core/Common.h"
#include "Graphics/DX12Common.h"

namespace Graphics
{

struct ConstantBufferMem
{
    ID3D12Resource* resource;
    usize resourceOffset;
    u8* cpuMem;
    u64 gpuMem;
    usize size;
};

class LinearConstantBuffer
{
  public:
    using Marker = usize;

    void Init(usize size, const wchar_t* name = nullptr);

    void Shutdown();

    [[nodiscard]] ConstantBufferMem Alloc(usize size, usize align);

    [[nodiscard]] Marker BeginTemp() const { return mUsed; };

    void RestoreMarker(Marker marker)
    {
        ASSERT(marker <= mUsed);
        mUsed = marker;
    }

    [[nodiscard]] u64 GetGpuBase() const { return mGpuMem; }

  private:
    ID3D12Resource* mResource = nullptr;
    u8* mCpuMem = nullptr;
    u64 mGpuMem = 0;
    usize mUsed = 0;
    usize mSize = 0;
};
} // namespace Graphics
