#pragma once

#include "Graphics/DX12Common.h"
#include "Graphics/Graphics.h"
#include "Lib/Types.h"

namespace Graphics
{
struct UploadContext
{
    ID3D12GraphicsCommandList* cmdList = nullptr;
    u8* mapped = nullptr;
    ID3D12Resource* buffer = nullptr;
    usize bufferOffset = 0;
    void* submission = nullptr;
};

class UploadBuffer
{
  public:
    void Init(usize size, const wchar_t* name = nullptr);

    void Shutdown();

    UploadContext ResourceUploadBegin(usize size, usize align);

    void ResourceUploadSubmit(const UploadContext& ctx);

    void ClearPending(u64 waitCount = 0);

    void Flush();

  private:
    struct UploadSubmission
    {
        ID3D12GraphicsCommandList* cmdList = nullptr;
        ID3D12CommandAllocator* cmdAllocator = nullptr;
        usize bufFootprint = 0;
        usize bufOffset = 0;
        u64 fenceValue = 0;

        void Reset()
        {
            bufOffset = 0;
            bufFootprint = 0;
            fenceValue = 0;
        }
    };

    UploadSubmission* AllocSubmission(usize size, usize align);

  private:
    static constexpr usize MAX_SUBMISSIONS = 16;

    UploadSubmission mUploadSubmissions[MAX_SUBMISSIONS]{};
    usize mUploadSubmissionStart = 0;
    usize mUploadSubmissionCount = 0;

    ID3D12Resource* mBuffer = nullptr;
    u8* mMapped = nullptr;
    usize mBufSize = 0;
    usize mBufStart = 0;
    usize mBufInUseBytes = 0;

    ID3D12CommandQueue* mQueue = nullptr;
    ID3D12Fence* mFence = nullptr;
    HANDLE mEventHandle = nullptr;
    u64 mFenceValue = 0;
};
} // namespace Graphics
