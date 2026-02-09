#include "Memory.h"

#include <cstdint>
#include "Common.h"
#include "Platform.h"
// Credit Jason Gregory's Game Engine Architecture
static constexpr uintptr_t AlignAddress(uintptr_t addr, size_t align)
{
    const size_t mask = align - 1;
    ASSERT((align & mask) == 0);
    return (addr + mask) & ~mask;
}

template <typename T>
static constexpr T* AlignPtr(T* ptr, size_t align)
{
    return reinterpret_cast<T*>(
        AlignAddress(reinterpret_cast<uintptr_t>(ptr), align));
}

static uintptr_t RoundPageUp(uintptr_t addr)
{
    return AlignAddress(addr, Platform::g_info.pageSize);
}

ArenaAllocator::ArenaAllocator(size_t committed, size_t reserved)
{
    Init(committed, reserved);
}

ArenaAllocator::ArenaAllocator(ArenaAllocator&& other)
    : m_Base{other.m_Base}, m_Offset{other.m_Offset},
      m_Committed{other.m_Committed}, m_Reserved{other.m_Reserved}

{
    other.m_Base = nullptr;
    other.m_Offset = 0;
    other.m_Committed = 0;
    other.m_Reserved = 0;
}

ArenaAllocator& ArenaAllocator::operator=(ArenaAllocator&& other)
{
    if (&other == this)
        return *this;

    Free();
    m_Base = other.m_Base;
    m_Reserved = other.m_Reserved;
    m_Committed = other.m_Committed;
    m_Offset = other.m_Offset;

    other.m_Base = nullptr;
    other.m_Reserved = 0;
    other.m_Committed = 0;
    other.m_Offset = 0;

    return *this;
}

void* ArenaAllocator::Allocate(size_t numBytes, size_t align)
{
    const size_t alignedOff = AlignAddress(m_Offset, align);
    const size_t offsetNew = alignedOff + numBytes;

    ASSERT(offsetNew <= m_Reserved);

    if (offsetNew >= m_Committed)
    {
        const uintptr_t commitBegin =
            reinterpret_cast<uintptr_t>(m_Base) + m_Committed;
        const size_t commitSize = RoundPageUp(offsetNew - commitBegin);
        Platform::CommitReservedPages(reinterpret_cast<void*>(commitBegin),
                                      commitSize);
        m_Committed += commitSize;
    }
    void* const ptr = reinterpret_cast<void*>(
        reinterpret_cast<uintptr_t>(m_Base) + alignedOff);
    m_Offset = offsetNew;
    return ptr;
}

void ArenaAllocator::RestoreMarker(ArenaMarker marker)
{
    ASSERT(marker <= m_Offset);
    m_Offset = marker;
}

void ArenaAllocator::Reset()
{
    m_Offset = 0;
}

void ArenaAllocator::Free()
{
    if (m_Base != nullptr)
        Platform::FreePages(m_Base, m_Reserved);
}

void ArenaAllocator::Init(size_t committed, size_t reserved)
{
    if (reserved == 0)
        reserved = committed;
    ASSERT(committed <= reserved);
    ASSERT(reserved > 0);
    m_Committed = committed;
    m_Reserved = reserved;

    m_Base = Platform::ReservePages(nullptr, reserved);
    if (m_Committed > 0)
    {
        Platform::CommitReservedPages(m_Base, m_Committed);
    }

    m_Offset = 0;
}
