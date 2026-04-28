#pragma once

#include "Core/Common.h"

constexpr usize operator""_KB(usize bytes)
{
    return bytes << 10;
}

constexpr usize operator""_MB(usize bytes)
{
    return bytes << 20;
}

constexpr usize operator""_GB(usize bytes)
{
    return bytes << 30;
}

constexpr usize operator""_TB(usize bytes)
{
    return bytes << 40;
}

using ArenaMarker = size_t;

class ArenaAllocator
{
  public:
    ArenaAllocator() = default;
    ArenaAllocator(size_t committed, size_t reserved);

    ArenaAllocator(const ArenaAllocator&) = delete;
    ArenaAllocator(ArenaAllocator&&);

    ArenaAllocator& operator=(const ArenaAllocator&) = delete;
    ArenaAllocator& operator=(ArenaAllocator&&);

    template <typename T> T* Allocate()
    {
        return static_cast<T*>(Allocate(sizeof(T), alignof(T)));
    }

    template <typename T> T* AllocateArr(usize count)
    {
        return static_cast<T*>(Allocate(sizeof(T) * count, alignof(T)));
    }

    void* Allocate(size_t numBytes) { return Allocate(numBytes, 8); }

    void* Allocate(size_t numBytes, size_t align);

    ArenaMarker GetMarker() const { return mOffset; }

    void RestoreMarker(ArenaMarker marker);

    void Reset();

    void Free();

    void Init(size_t committed, size_t reserved);

  private:
    void* mBase;
    size_t mOffset;
    size_t mCommitted;
    size_t mReserved;
};

class ArenaScope
{
  public:
    explicit ArenaScope(ArenaAllocator& alloc)
        : mAlloc{alloc}, mMarker{alloc.GetMarker()}
    {
    }

    ~ArenaScope() { mAlloc.RestoreMarker(mMarker); }

    ArenaAllocator& GetArena() const { return mAlloc; }

    template <typename T> T* Allocate() { return mAlloc.Allocate<T>(); }

    template <typename T> T* AllocateArr(usize count)
    {
        return mAlloc.AllocateArr<T>(count);
    }

    void* Allocate(size_t numBytes) { return mAlloc.Allocate(numBytes); }

    void* Allocate(size_t numBytes, size_t align)
    {
        return mAlloc.Allocate(numBytes, align);
    }

  private:
    ArenaAllocator& mAlloc;
    ArenaMarker mMarker;
};

// NOTE: These would need to be thread safe or duplicated per thread once I
// implement multithreading
inline ArenaAllocator gSingleFrameAllocator;
inline ArenaAllocator gPermanentAllocator;
inline thread_local ArenaAllocator gScratchAllocator;

enum class AllocTag
{
    SingleFrame,
    Permanent,
    Scratch
};

// TODO: Implement custom general purpose new and delete

inline void* operator new(usize size, AllocTag tag, usize align) noexcept
{
    switch (tag)
    {
    case AllocTag::SingleFrame:
        return gSingleFrameAllocator.Allocate(size, align);
    case AllocTag::Permanent: return gPermanentAllocator.Allocate(size, align);
    case AllocTag::Scratch: return gScratchAllocator.Allocate(size, align);
    default: return nullptr;
    }
}

inline void* operator new(usize size, AllocTag tag) noexcept
{
    switch (tag)
    {
    case AllocTag::SingleFrame: return gSingleFrameAllocator.Allocate(size);
    case AllocTag::Permanent: return gPermanentAllocator.Allocate(size);
    case AllocTag::Scratch: return gScratchAllocator.Allocate(size);
    default: return nullptr;
    }
}

inline void operator delete([[maybe_unused]] void* ptr,
                            [[maybe_unused]] AllocTag tag,
                            [[maybe_unused]] usize align)
{
}

inline void operator delete([[maybe_unused]] void* ptr,
                            [[maybe_unused]] AllocTag tag)
{
}

// template <typename T, typename Deleter = DefaultDeleter<T>>
// class UniquePtr : private Deleter
// {
//   public:
//     using Pointer = T*;
//     using ConstPointer = const T*;
//     using Reference = T&;
//     using ConstReference = const T&;
//     using Value = T;
//
//     UniquePtr() : Deleter{}, m_ptr{nullptr} {}
//
//     explicit UniquePtr(T* ptr, const Deleter& deleter = Deleter{})
//         : Deleter{deleter}, m_ptr{ptr}
//     {
//     }
//     UniquePtr(const UniquePtr&) = delete;
//     UniquePtr(UniquePtr&& other)
//         : Deleter{Move(other.GetDeleter())}, m_ptr{other.m_ptr}
//     {
//         other.m_ptr = nullptr;
//     }
//
//     ~UniquePtr()
//     {
//         if (m_ptr)
//         {
//             GetDeleter()(m_ptr);
//             m_ptr = nullptr;
//         }
//     }
//
//     UniquePtr& operator=(const UniquePtr&) = delete;
//
//     UniquePtr& operator=(UniquePtr&& other)
//     {
//         if (&other != this)
//         {
//             GetDeleter()(m_ptr);
//             m_ptr = other.m_ptr;
//             GetDeleter() = Move(other.GetDeleter());
//             other.m_ptr = nullptr;
//         }
//         return *this;
//     }
//
//     Pointer operator->() { return m_ptr; }
//     ConstPointer operator->() const { return m_ptr; }
//
//     Reference operator*() { return *m_ptr; }
//     ConstReference operator*() const { return *m_ptr; }
//
//     Pointer Get() { return m_ptr; }
//     ConstPointer Get() const { return m_ptr; }
//
//     void Release()
//     {
//         GetDeleter()(m_ptr);
//         m_ptr = nullptr;
//     }
//
//   private:
//     Deleter& GetDeleter() { return *this; }
//
//     T* m_ptr;
// };
