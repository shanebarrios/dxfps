#pragma once

#include "Lib/Types.h"
#include "Lib/Utility.h"
#include "Platform/Platform.h"

class Arena;

template <typename T> class ResourcePool
{
  public:
    void Init(usize count);

    void Shutdown();

    T* Resolve(Handle<T> handle);

    template <typename... Args> Handle<T> Alloc(Args&&... args);

    bool Free(Handle<T> handle);

  private:
    T* ResolveInternal(u32 index)
    {
        return reinterpret_cast<T*>(mSlots[index].resourceStorage);
    }

  private:
    struct Slot
    {
        alignas(T) u8 resourceStorage[sizeof(T)];
        u32 gen;
        bool8 present;
        Slot* next;
    };

    Slot* mSlots = nullptr;
    Slot* mFreeHead = nullptr;
    usize mCount = 0;
};

template <typename T> void ResourcePool<T>::Init(usize count)
{
    mCount = count;
    mSlots = static_cast<Slot*>(
        Platform::CommitAndReservePages(nullptr, count * sizeof(Slot)));
    for (usize i = 0; i < count; i++)
    {
        mSlots[i].gen = 1;
        mSlots[i].present = false;
        if (i < count - 1)
            mSlots[i].next = &mSlots[i + 1];
        else
            mSlots[i].next = nullptr;
    }
    mFreeHead = mSlots;
}

template <typename T> void ResourcePool<T>::Shutdown()
{
    if constexpr (!IsTriviallyDestructible<T>::Value)
    {
        for (usize i = 0; i < mCount; i++)
        {
            if (mSlots[i].present)
                ResolveInternal(i)->~T();
        }
    }

    Platform::FreePages(mSlots, 0);
    mSlots = mFreeHead = nullptr;
    mCount = 0;
}

template <typename T> T* ResourcePool<T>::Resolve(Handle<T> handle)
{
    if (handle.index >= mCount)
        return nullptr;

    Slot& slot = mSlots[handle.index];
    if (!slot.present || slot.gen != handle.gen)
        return nullptr;

    return reinterpret_cast<T*>(slot.resourceStorage);
}

template <typename T>
template <typename... Args>
Handle<T> ResourcePool<T>::Alloc(Args&&... args)
{
    ASSERT(mFreeHead);

    Slot* slot = mFreeHead;
    slot->present = true;
    new (&slot->resourceStorage) T(Forward<Args>(args)...);

    mFreeHead = slot->next;

    const u32 index = slot - mSlots;
    return Handle<T>{.index = index, .gen = slot->gen};
}

template <typename T> bool ResourcePool<T>::Free(Handle<T> handle)
{
    if (handle.index >= mCount)
        return false;

    Slot& slot = mSlots[handle.index];
    if (!slot.present || slot.gen != handle.gen)
        return false;

    reinterpret_cast<T*>(slot.resourceStorage)->~T();
    slot.present = false;
    slot.gen++;

    slot.next = mFreeHead;
    mFreeHead = &slot;

    return true;
}
