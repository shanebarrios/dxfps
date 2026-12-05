#pragma once

#include "Lib/HashTable.h"
#include "Lib/String.h"
#include "Lib/Types.h"

class Arena;

template <typename T> class AssetPool
{
  public:
    void Init(usize count);

    void Shutdown();

    T* Resolve(AssetHandle<T> handle);

    bool Release(AssetHandle<T> handle);

    AssetHandle<T> LoadOrGet(StringID id);

    AssetHandle<T> Get(StringID id);

    template <typename... Args>
    AssetHandle<T> Create(StringID id, Args&&... args);

    template <typename F> 
    requires requires(F f, u32 i, T& t)
    {
        f(i, t);
    }
    void ForEach(F&& f)
    {
        for (u32 i = 0; i < mCount; i++)
            if (mSlots[i].present)
                Forward<F>(f)(i, *ResolveInternal(i));
    }

  private:
    T* ResolveInternal(u32 index)
    {
        return reinterpret_cast<T*>(mSlots[index].resourceStorage);
    }

  private:
    struct Slot
    {
        alignas(T) u8 resourceStorage[sizeof(T)];
        StringID id;
        u32 gen;
        u32 refCount;
        bool8 present;
        Slot* next;
    };

    Slot* mSlots = nullptr;
    Slot* mFreeHead = nullptr;
    usize mCount = 0;
    HashTable<StringID, u32> mIdToIndex;
};
