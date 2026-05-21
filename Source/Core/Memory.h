#pragma once

#include "Lib/Types.h"
#include "Lib/Utility.h"

extern "C"
{
    void* memcpy(void* dst, const void* src, usize n);
    void* memset(void* dst, int val, usize n);
    int memcmp(const void* s1, const void* s2, usize n);
}

#pragma intrinsic(memcpy, memset, memcmp)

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

class Arena
{
  public:
    Arena() = default;
    Arena(size_t committed, size_t reserved);

    Arena(const Arena&) = delete;
    Arena(Arena&&);

    Arena& operator=(const Arena&) = delete;
    Arena& operator=(Arena&&);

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

    const void* GetCurPtr() const { return mBase; }

    bool32 IsInitialized() const { return mBase != nullptr; }

    friend struct ArenaResource;

  private:
    void* mBase = nullptr;
    size_t mOffset = 0;
    size_t mCommitted = 0;
    size_t mReserved = 0;
};

class ArenaScope
{
  public:
    ArenaScope(Arena& alloc)
        : mAlloc{alloc}, mMarker{alloc.GetMarker()}
    {
    }

    ~ArenaScope() { mAlloc.RestoreMarker(mMarker); }

    Arena& GetArena() const { return mAlloc; }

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
    Arena& mAlloc;
    ArenaMarker mMarker;
};

class MemorySystem
{
  public:
    void Init();
    void InitThread();
    void Shutdown();
    void ShutdownThread();

    [[nodiscard]] Arena& GetPermanentArena() { return mPermanentArena; }
    [[nodiscard]] Arena& GetFrameArena() { return mFrameArena; }

    [[nodiscard]] Arena& GetScratch(Arena* conflict = nullptr);

    void EndFrame();

  private:
    Arena mPermanentArena;
    Arena mFrameArena;
};

inline MemorySystem gMemorySystem;

template <typename T> class Allocator
{
  public:
    Allocator() = default;

    template <typename U> Allocator(const Allocator<U>&) {}

    [[nodiscard]] constexpr T* Allocate(usize n)
    {
        return static_cast<T*>(::operator new(n * sizeof(T)));
    }

    constexpr void Deallocate(T* p, [[maybe_unused]] usize n)
    {
        ::operator delete(p);
    }

    template <typename X, typename... Args>
    constexpr void Construct(X* xp, Args&&... args)
    {
        ::new (static_cast<void*>(xp)) X(Forward<Args>(args)...);
    }

    template <typename X> constexpr void Destroy(X* xp) { xp->~X(); }

    template <typename U> struct Rebind
    {
        using Other = Allocator<U>;
    };
};

struct MemoryResource
{
    virtual void* Allocate(usize size, usize align) = 0;
    virtual void Deallocate(void* p, usize size, usize align) = 0;
    virtual ~MemoryResource() = default;
};

struct HeapResource : MemoryResource
{
    void* Allocate(usize size, [[maybe_unused]] usize align) override
    {
        return ::operator new(size);
    }

    void Deallocate(void* p, [[maybe_unused]] usize size,
                    [[maybe_unused]] usize alignment) override
    {
        ::operator delete(p);
    }
};

struct ArenaResource : MemoryResource
{
    Arena& arena;

    explicit ArenaResource(Arena& arena_) : arena{arena_} {}

    void* Allocate(usize size, usize align) override
    {
        return arena.Allocate(size, align);
    }

    void Deallocate([[maybe_unused]] void* p, [[maybe_unused]] usize size,
                    [[maybe_unused]] usize align) override
    {
    }
};

template <typename T> class PolymorphicAllocator
{
  public:
    template <typename U>
    PolymorphicAllocator(const PolymorphicAllocator<U>& other)
        : mResource{other.mResource}
    {
    }

    explicit PolymorphicAllocator(MemoryResource* resource)
        : mResource{resource}
    {
    }

    T* Allocate(usize n)
    {
        return static_cast<T*>(mResource->Allocate(n * sizeof(T), alignof(T)));
    }

    void Deallocate(T* p, usize n)
    {
        mResource->Deallocate(p, n * sizeof(T), alignof(T));
    }

    template <typename X, typename... Args> void Construct(X* p, Args&&... args)
    {
        ::new (static_cast<void*>(p)) X(Forward<Args>(args)...);
    }

    template <typename X> void Destroy(X* p) { p->~X(); }

    template <typename U> struct Rebind
    {
        using Other = PolymorphicAllocator<U>;
    };

  private:
    MemoryResource* mResource;
};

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
        return gMemorySystem.GetFrameArena().Allocate(size, align);
    case AllocTag::Permanent:
        return gMemorySystem.GetPermanentArena().Allocate(size, align);
    default: return nullptr;
    }
}

inline void* operator new(usize size, AllocTag tag) noexcept
{
    switch (tag)
    {
    case AllocTag::SingleFrame:
        return gMemorySystem.GetFrameArena().Allocate(size);
    case AllocTag::Permanent:
        return gMemorySystem.GetPermanentArena().Allocate(size);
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
