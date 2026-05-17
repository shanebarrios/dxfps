#include "Core/Memory.h"

#include "Lib/Array.h"
#include "Lib/Assert.h"
#include "Lib/Types.h"
#include "Platform/Platform.h"
#include <cstdint>
// Credit Jason Gregory's Game Engine Architecture
static constexpr uintptr_t AlignAddress(uintptr_t addr, size_t align)
{
    const size_t mask = align - 1;
    ASSERT((align & mask) == 0);
    return (addr + mask) & ~mask;
}

template <typename T> static constexpr T* AlignPtr(T* ptr, size_t align)
{
    return reinterpret_cast<T*>(
        AlignAddress(reinterpret_cast<uintptr_t>(ptr), align));
}

static uintptr_t RoundPageUp(uintptr_t addr)
{
    return AlignAddress(addr, Platform::gInfo.pageSize);
}

Arena::Arena(size_t committed, size_t reserved)
{
    Init(committed, reserved);
}

Arena::Arena(Arena&& other)
    : mBase{other.mBase}, mOffset{other.mOffset}, mCommitted{other.mCommitted},
      mReserved{other.mReserved}

{
    other.mBase = nullptr;
    other.mOffset = 0;
    other.mCommitted = 0;
    other.mReserved = 0;
}

Arena& Arena::operator=(Arena&& other)
{
    if (&other == this)
        return *this;

    Free();
    mBase = other.mBase;
    mReserved = other.mReserved;
    mCommitted = other.mCommitted;
    mOffset = other.mOffset;

    other.mBase = nullptr;
    other.mReserved = 0;
    other.mCommitted = 0;
    other.mOffset = 0;

    return *this;
}

void* Arena::Allocate(size_t numBytes, size_t align)
{
    const size_t alignedOff = AlignAddress(mOffset, align);
    const size_t offsetNew = alignedOff + numBytes;

    ASSERT(offsetNew <= mReserved);

    if (offsetNew >= mCommitted)
    {
        const uintptr_t commitBegin =
            reinterpret_cast<uintptr_t>(mBase) + mCommitted;
        const size_t commitSize = RoundPageUp(offsetNew - commitBegin);
        Platform::CommitReservedPages(reinterpret_cast<void*>(commitBegin),
                                      commitSize);
        mCommitted += commitSize;
    }
    void* const ptr = reinterpret_cast<void*>(
        reinterpret_cast<uintptr_t>(mBase) + alignedOff);
    mOffset = offsetNew;
    return ptr;
}

void Arena::RestoreMarker(ArenaMarker marker)
{
    ASSERT(marker <= mOffset);
    mOffset = marker;
}

void Arena::Reset()
{
    mOffset = 0;
}

void Arena::Free()
{
    if (mBase != nullptr)
    {
        Platform::FreePages(mBase, mReserved);
        mBase = nullptr;
    }
}

void Arena::Init(size_t committed, size_t reserved)
{
    if (reserved == 0)
        reserved = committed;
    ASSERT(committed <= reserved);
    ASSERT(reserved > 0);
    mCommitted = committed;
    mReserved = reserved;

    mBase = Platform::ReservePages(nullptr, reserved);
    if (mCommitted > 0)
    {
        Platform::CommitReservedPages(mBase, mCommitted);
    }

    mOffset = 0;
}

static thread_local Array<Arena, 2> sScratchArenas;

void MemorySystem::Init()
{
    mPermanentArena.Init(4_MB, 512_MB);
    mFrameArena.Init(4_MB, 512_MB);
    InitThread();
}

void MemorySystem::InitThread()
{
    for (Arena& arena : sScratchArenas)
    {
        if (!arena.IsInitialized())
            arena.Init(4_MB, 512_MB);
    }
}

void MemorySystem::Shutdown()
{
    mPermanentArena.Free();
    mFrameArena.Free();
    ShutdownThread();
}

void MemorySystem::ShutdownThread()
{
    for (Arena& arena : sScratchArenas)
        arena.Free();
}

void MemorySystem::EndFrame()
{
    mFrameArena.Reset();
}

Arena& MemorySystem::GetScratch(Arena* conflict)
{
    if (&sScratchArenas[0] == conflict)
        return sScratchArenas[1];
    return sScratchArenas[0];
}
