#include "Core/AssetPool.h"
#include "Core/AssetLoader.h"
#include "Core/AssetManager.h"
#include "Core/Logger.h"
#include "Lib/HashTable.h"
#include "Lib/String.h"
#include "Lib/Types.h"
#include "Platform/Platform.h"

template <typename T> T* AssetHandle<T>::operator->()
{
    return gAssetManager.Resolve(*this);
}

template <typename T> const T* AssetHandle<T>::operator->() const
{
    return const_cast<const T*>(gAssetManager.Resolve(*this));
}

template <typename T> T& AssetHandle<T>::operator*()
{
    return *gAssetManager.Resolve(*this);
}

template <typename T> const T& AssetHandle<T>::operator*() const
{
    return const_cast<const T&>(*gAssetManager.Resolve(*this));
}

template <typename T> void AssetPool<T>::Init(usize count)
{
    mCount = count;
    mSlots = static_cast<Slot*>(
        Platform::CommitAndReservePages(nullptr, count * sizeof(Slot)));
    for (usize i = 0; i < count; i++)
    {
        mSlots[i].gen = 1;
        mSlots[i].present = false;
        mSlots[i].refCount = 0;
        if (i < count - 1)
            mSlots[i].next = &mSlots[i + 1];
        else
            mSlots[i].next = nullptr;
    }
    mFreeHead = mSlots;
}

template <typename T> void AssetPool<T>::Shutdown()
{
    for (u32 i = 0; i < mCount; i++)
    {
        if (mSlots[i].present)
        {
            T* asset = ResolveInternal(i);
            AssetLoader<T>::Unload(*asset);
            asset->~T();
        }
    }

    Platform::FreePages(mSlots, 0);
    mSlots = mFreeHead = nullptr;
    mCount = 0;
}

template <typename T> T* AssetPool<T>::Resolve(AssetHandle<T> handle)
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
AssetHandle<T> AssetPool<T>::Create(StringID id, Args&&... args)
{
    ASSERT(mFreeHead);

    Slot* slot = mFreeHead;
    slot->present = true;
    slot->refCount = 1;
    slot->id = id;
    new (&slot->resourceStorage) T(Forward<Args>(args)...);

    mFreeHead = slot->next;

    const u32 index = static_cast<u32>(slot - mSlots);
    mIdToIndex.Insert(id, index);

    return AssetHandle<T>{.index = index, .gen = slot->gen};
}

template <typename T> bool AssetPool<T>::Release(AssetHandle<T> handle)
{
    if (handle.index >= mCount)
        return false;

    Slot& slot = mSlots[handle.index];
    if (!slot.present || slot.gen != handle.gen || slot.refCount == 0)
        return false;

    slot.refCount--;

    if (slot.refCount == 0)
    {
        AssetLoader<T>::Unload(*ResolveInternal(handle.index));
        reinterpret_cast<T*>(slot.resourceStorage)->~T();
        slot.present = false;
        slot.gen++;
        slot.next = mFreeHead;
        mFreeHead = &slot;
        mIdToIndex.Remove(slot.id);
    }

    return true;
}

template <typename T> static constexpr const char* GetNameForAssetType()
{
    if constexpr (IsSameV<T, Gfx::Mesh>)
        return "mesh";
    else if constexpr (IsSameV<T, Gfx::Texture>)
        return "texture";
    else if constexpr (IsSameV<T, Material>)
        return "material";
    else if constexpr (IsSameV<T, Prefab>)
        return "prefab";
    else
        return "unknown";
}

template <typename T> AssetHandle<T> AssetPool<T>::LoadOrGet(StringID id)
{
    if (!id)
        return {};
    if (auto it = mIdToIndex.Find(id); it != mIdToIndex.end())
    {
        const u32 index = it->second;
        mSlots[index].refCount++;
        return AssetHandle<T>{.index = index, .gen = mSlots[index].gen};
    }
    AssetHandle<T> handle = Create(id); // TODO: Restore this if this fails
    Optional<String> path = gAssetManager.ResolveHashedPath(id);
    if (!path)
    {
        LOG_ERROR("Failed to find interned path for {}", id);
        return {};
    }

    const bool success =
        AssetLoader<T>::Load(*path, *ResolveInternal(handle.index));
    if (success)
    {
        LOG_INFO("Loaded {} at {}", GetNameForAssetType<T>(), *path);
        return handle;
    }
    else
    {
        LOG_ERROR("Failed to load {} at {}", GetNameForAssetType<T>(), *path);
        return {};
    }
}

template <typename T> AssetHandle<T> AssetPool<T>::Get(StringID id)
{
    if (auto it = mIdToIndex.Find(id); it != mIdToIndex.end())
    {
        const u32 index = it->second;
        mSlots[index].refCount++;
        return AssetHandle<T>{.index = index, .gen = mSlots[index].gen};
    }
    LOG_ERROR("Failed to get {} with ID {}", GetNameForAssetType<T>(), id);
    return {};
}

template struct AssetHandle<Gfx::Texture>;
template struct AssetHandle<Gfx::Mesh>;
template struct AssetHandle<Material>;
template struct AssetHandle<Prefab>;

template class AssetPool<Gfx::Texture>;
template class AssetPool<Gfx::Mesh>;
template class AssetPool<Material>;
template class AssetPool<Prefab>;
