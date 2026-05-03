#include "Graphics/UploadBuffer.h"
#include "Graphics/DX12Utils.h"
#include "Graphics/GraphicsDevice.h"
#include "Lib/Assert.h"
#include "Lib/String.h"
#include "Lib/Utility.h"
#include "Platform/Win32/Win32Common.h"

namespace Graphics
{
void UploadBuffer::Init(usize size, const wchar_t* name)
{
    mBufSize = size;
    ID3D12Device* device = GetNativeDevice();
    const D3D12_HEAP_PROPERTIES heapProps =
        DX12::Utils::HeapProperties(D3D12_HEAP_TYPE_UPLOAD);
    const D3D12_RESOURCE_DESC bufferDesc =
        DX12::Utils::BufferResourceDesc(size);
    HR_CHECK(device->CreateCommittedResource(
        &heapProps, D3D12_HEAP_FLAG_CREATE_NOT_ZEROED, &bufferDesc,
        D3D12_RESOURCE_STATE_GENERIC_READ, nullptr, IID_PPV_ARGS(&mBuffer)));

    const D3D12_COMMAND_QUEUE_DESC commandDesc = {
        .Type = D3D12_COMMAND_LIST_TYPE_COPY,
        .Priority = 0,
        .Flags = D3D12_COMMAND_QUEUE_FLAG_NONE,
        .NodeMask = 0};
    HR_CHECK(device->CreateCommandQueue(&commandDesc, IID_PPV_ARGS(&mQueue)));

    HR_CHECK(
        device->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&mFence)));

    for (usize i = 0; i < MAX_SUBMISSIONS; i++)
    {
        UploadSubmission& submission = mUploadSubmissions[i];
        HR_CHECK(device->CreateCommandAllocator(
            D3D12_COMMAND_LIST_TYPE_COPY,
            IID_PPV_ARGS(&submission.cmdAllocator)));
        HR_CHECK(device->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_COPY,
                                           submission.cmdAllocator, nullptr,
                                           IID_PPV_ARGS(&submission.cmdList)));
        submission.cmdList->Close();
    }
    mEventHandle = CreateEventA(nullptr, false, false, nullptr);

    mBuffer->Map(0, nullptr, reinterpret_cast<void**>(&mMapped));

    if (name)
    {
        wchar_t str[256];
        const usize nameLen = StrLen(name);
        memcpy_s(str, 256, name, nameLen);
        // +1 for null terminator
        memcpy_s(str + nameLen, 256 - nameLen, L"Buffer",
                 StrLen(L"Buffer") + 1);
        str[255] = '\0';
        mBuffer->SetName(str);
        memcpy_s(str + nameLen, 256 - nameLen, L"Queue", StrLen(L"Queue") + 1);
        str[255] = '\0';
        mQueue->SetName(str);
        memcpy_s(str + nameLen, 256 - nameLen, L"Queue", StrLen(L"Fence") + 1);
        str[255] = '\0';
        mFence->SetName(str);
    }
}

void UploadBuffer::Shutdown()
{
    Flush();
    mBuffer->Unmap(0, nullptr);

    for (usize i = 0; i < MAX_SUBMISSIONS; i++)
    {
        UploadSubmission& submission = mUploadSubmissions[i];
        submission.cmdList->Release();
        submission.cmdAllocator->Release();
    }

    mFence->Release();
    mQueue->Release();
    mBuffer->Release();
    CloseHandle(mEventHandle);
}

void UploadBuffer::Flush()
{
    ClearPending(static_cast<u64>(-1));
}

void UploadBuffer::ClearPending(u64 waitCount)
{
    usize i;
    const usize pendingStart =
        (static_cast<isize>(mUploadSubmissionStart) -
         static_cast<isize>(mUploadSubmissionCount) + MAX_SUBMISSIONS) %
        MAX_SUBMISSIONS;
    for (i = 0; i < mUploadSubmissionCount; i++)
    {
        const usize index = (pendingStart + i) % MAX_SUBMISSIONS;
        UploadSubmission& submission = mUploadSubmissions[index];
        if (mFence->GetCompletedValue() >= submission.fenceValue)
        {
            mBufInUseBytes -= submission.bufFootprint;
            submission.cmdAllocator->Reset();
            submission.Reset();
        }
        else if (submission.fenceValue == static_cast<u64>(-1))
        {
            break;
        }
        else if (i < waitCount)
        {
            HR_CHECK(mFence->SetEventOnCompletion(submission.fenceValue,
                                                  mEventHandle));
            WaitForSingleObject(mEventHandle, INFINITE);
            mBufInUseBytes -= submission.bufFootprint;
            submission.cmdAllocator->Reset();
            submission.Reset();
        }
        else
        {
            break;
        }
    }
    mUploadSubmissionCount -= i;
}

UploadBuffer::UploadSubmission* UploadBuffer::AllocSubmission(usize size,
                                                              usize align)
{
    ASSERT(size > 0);

    usize alignedStart = align == 0 ? mBufStart : AlignUp(mBufStart, align);
    usize spaceNeeded = alignedStart - mBufStart + size;

    if (alignedStart + size > mBufSize)
    {
        alignedStart = 0;
        spaceNeeded = mBufSize - mBufStart + size;
    }

    if (spaceNeeded > mBufSize - mBufInUseBytes)
        return nullptr;

    UploadSubmission& submission = mUploadSubmissions[mUploadSubmissionStart];
    submission.bufOffset = alignedStart;
    submission.bufFootprint = spaceNeeded;
    submission.fenceValue = static_cast<u64>(-1);

    mBufInUseBytes += spaceNeeded;
    mBufStart = (alignedStart + size) % mBufSize;
    mUploadSubmissionCount++;
    mUploadSubmissionStart = (mUploadSubmissionStart + 1) % MAX_SUBMISSIONS;

    return &submission;
}

UploadContext UploadBuffer::ResourceUploadBegin(usize size, usize align)
{
    if (align != 0)
        size = AlignUp(size, align);
    ASSERT(size < mBufSize);

    ClearPending();
    UploadSubmission* submission = AllocSubmission(size, align);
    while (submission == nullptr)
    {
        ClearPending(1);
        submission = AllocSubmission(size, align);
    }

    submission->cmdList->Reset(submission->cmdAllocator, nullptr);

    const UploadContext ctx = {.cmdList = submission->cmdList,
                               .mapped = mMapped + submission->bufOffset,
                               .buffer = mBuffer,
                               .bufferOffset = submission->bufOffset,
                               .submission = submission};
    return ctx;
}

void UploadBuffer::ResourceUploadSubmit(const UploadContext& ctx)
{
    auto submission = static_cast<UploadSubmission*>(ctx.submission);
    submission->fenceValue = ++mFenceValue;

    ctx.cmdList->Close();
    ID3D12CommandList* const cmdLists[] = {ctx.cmdList};
    mQueue->ExecuteCommandLists(1, cmdLists);
    mQueue->Signal(mFence, mFenceValue);
}
} // namespace Graphics
