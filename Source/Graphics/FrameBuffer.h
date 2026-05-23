#pragma once

#include "Graphics/Graphics.h"
#include "Graphics/GraphicsDevice.h"

template <typename T> class FrameBuffer
{
  public:
    void Init(usize size, Graphics::BufferViewFlags viewFlags)
    {
        for (auto*& buf : mBufs)
        {
            buf = gGraphicsDevice.CreateBuffer(
                {.size = sizeof(T) * size,
                 .stride = sizeof(T),
                 .viewFlags = viewFlags,
                 .access = Graphics::BufferAccess::GPUUpload});
        }
        mViewFlags = viewFlags;
    }

    void Shutdown()
    {
        for (auto*& buf : mBufs)
        {
            gGraphicsDevice.DestroyBuffer(buf);
            buf = nullptr;
        }
    }

    T* GetMapped() { return reinterpret_cast<T*>(GetCurBuf()->mapped); }
    const T* GetMapped() const
    {
        return reinterpret_cast<const T*>(GetCurBuf()->mapped);
    }

    T& operator[](usize i) { return GetMapped()[i]; }
    const T& operator[](usize i) const { return GetMapped()[i]; }

    Graphics::DescriptorIndex GetSRV() const
    {
        return GetCurBuf()->GetSRVIndex();
    }

    Graphics::DescriptorIndex GetUAV() const
    {
        return GetCurBuf()->GetUAVIndex();
    }

    Graphics::DescriptorIndex GetCBV() const
    {
        return GetCurBuf()->GetCBVIndex();
    }

  private:
    Graphics::GPUBuffer* GetCurBuf()
    {
        return mBufs[gGraphicsDevice.GetFrameIndex()];
    }
    const Graphics::GPUBuffer* GetCurBuf() const
    {
        return mBufs[gGraphicsDevice.GetFrameIndex()];
    }

  private:
    Array<Graphics::GPUBuffer*, Graphics::FramesInFlight> mBufs{};
    Graphics::BufferViewFlags mViewFlags{};
};
