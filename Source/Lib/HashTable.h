#pragma once

#include "Lib/String.h"
#include "Lib/Types.h"
#include "Lib/Utility.h"
#include <intrin.h>

namespace detail
{
inline u64 HashU64(const u8* bytes, usize numBytes)
{
    constexpr u64 fnvOffsetBasis = 14695981039346656037ull;
    constexpr u64 fnvPrime = 1099511628211ull;

    u64 hash = fnvOffsetBasis;

    for (usize i = 0; i < numBytes; i++)
    {
        hash = hash ^ bytes[i];
        hash = hash * fnvPrime;
    }
    return hash;
}
} // namespace detail

template <typename T> struct Hash
{
    u64 operator()(const T& val) const
    {
        return detail::HashU64(reinterpret_cast<const u8*>(&val), sizeof(T));
    }
};

template <> struct Hash<String>
{
    u64 operator()(const String& val) const
    {
        return detail::HashU64(reinterpret_cast<const u8*>(val.Data()),
                               val.Size());
    }
};

template <> struct Hash<StringView>
{
    u64 operator()(StringView val) const
    {
        return detail::HashU64(reinterpret_cast<const u8*>(val.Data()),
                               val.Size());
    }
};

template <> struct Hash<StringID>
{
    u64 operator()(StringID val) const { return static_cast<u64>(val.value); }
};

template <typename T>
    requires IsIntegralV<T> || IsEnumV<T>
struct Hash<T>
{
    u64 operator()(T val) const { return static_cast<u64>(val); }
};

template <typename K, typename V, typename Alloc = Allocator<K>> class HashTable
{
  public:
    template <bool IsConst> class IteratorBase
    {
      public:
        template <bool> friend class IteratorBase;
        friend class HashTable;

        using TableRef =
            Conditional<IsConst, const HashTable&, HashTable&>::Type;
        using ValRef = Conditional<IsConst, const V&, V&>::Type;

        struct ArrowProxy
        {
            Pair<const K&, ValRef> pair;
            Pair<const K&, ValRef>* operator->() { return &pair; }
        };

        IteratorBase(TableRef table, usize index) : mTable{table}, mIndex{index}
        {
            NextAvailable();
        }

        Pair<const K&, ValRef> operator*()
        {
            return {mTable.mKeys[mIndex].key, mTable.mVals[mIndex]};
        }

        ArrowProxy operator->() { return ArrowProxy{**this}; }

        IteratorBase& operator++()
        {
            mIndex++;
            NextAvailable();
            return *this;
        }

        IteratorBase operator++(int)
        {
            IteratorBase tmp = *this;
            mIndex++;
            NextAvailable();
            return tmp;
        }

        bool operator==(const IteratorBase& other) const
        {
            return &mTable == &other.mTable && mIndex == other.mIndex;
        }

        bool operator!=(const IteratorBase& other) const
        {
            return &mTable != &other.mTable || mIndex != other.mIndex;
        }

      private:
        void NextAvailable()
        {
            for (; mIndex < mTable.mCapacity && !mTable.mKeys[mIndex].present;
                 mIndex++)
                ;
        }

      private:
        TableRef mTable;
        usize mIndex;
    };

    using Iterator = IteratorBase<false>;
    using ConstIterator = IteratorBase<true>;

    HashTable(usize capacityHint = 0, const Alloc& alloc = Alloc{});
    HashTable(const HashTable&);
    HashTable(HashTable&&);

    ~HashTable();

    HashTable& operator=(const HashTable&);
    HashTable& operator=(HashTable&&);

    usize Size() const { return mSize; }

    void Free();

    void Clear();

    Pair<Iterator, bool32> Insert(const K& key, const V& val);

    template <typename... Args>
    Pair<Iterator, bool32> TryEmplace(const K& key, Args&&... args);

    Iterator Find(const K& key);
    ConstIterator Find(const K& key) const;

    bool32 Remove(const K& key);

    V& operator[](const K& key);

  private:
    struct KeyEntry
    {
        K key;
        bool8 present;
    };

    using EntryAlloc = typename Alloc::template Rebind<KeyEntry>::Other;
    using ValAlloc = typename Alloc::template Rebind<V>::Other;

  public:
    Iterator begin() { return Iterator{*this, 0}; }
    ConstIterator begin() const { return ConstIterator{*this, 0}; }
    Iterator end() { return Iterator{*this, mCapacity}; }
    ConstIterator end() const { return ConstIterator{*this, mCapacity}; }

  private:
    void GrowIfNeeded();
    template <typename Ka, typename Va>
    Pair<Iterator, bool32> InsertInternal(Ka&& key, Va&& val);

  private:
    KeyEntry* mKeys;
    V* mVals;
    usize mSize;
    usize mCapacity;

    [[msvc::no_unique_address]] EntryAlloc mEntryAlloc;
    [[msvc::no_unique_address]] ValAlloc mValAlloc;
};

template <typename K, typename V, typename Alloc>
inline HashTable<K, V, Alloc>::HashTable(usize capacityHint, const Alloc& alloc)
    : mKeys{nullptr}, mVals{nullptr}, mSize{0}, mCapacity{0},
      mEntryAlloc{alloc}, mValAlloc{alloc}
{
    if (!capacityHint)
        return;

    auto nextPow2 = [](usize x) -> usize {
#ifdef _MSC_VER
        unsigned long index;
        _BitScanReverse64(&index, x - 1);
        return 1ull << (index + 1);
#else
        return x == 1 ? 1 : 1 << (64 - __builtin_clzl(x - 1));
#endif
    };

    const usize initCapacity = nextPow2(capacityHint);
    ASSERT(initCapacity > 0);

    mKeys = mEntryAlloc.Allocate(initCapacity);
    for (usize i = 0; i < initCapacity; i++)
        mKeys[i].present = false;

    mVals = mValAlloc.Allocate(initCapacity);
    mCapacity = initCapacity;
}

template <typename K, typename V, typename Alloc>
inline HashTable<K, V, Alloc>::HashTable(const HashTable& other)
    : mCapacity{other.mCapacity}, mSize{other.mSize},
      mEntryAlloc{other.mEntryAlloc}, mValAlloc{other.mValAlloc}
{
    mKeys = mEntryAlloc.Allocate(mCapacity);
    mVals = mValAlloc.Allocate(mCapacity);

    for (usize i = 0; i < mCapacity; i++)
    {
        mKeys[i].present = other.mKeys[i].present;
        if (mKeys[i].present)
        {
            mEntryAlloc.Construct(&mKeys[i].key, other.mKeys[i].key);
            mValAlloc.Construct(&mVals[i], other.mVals[i]);
        }
    }
}

template <typename K, typename V, typename Alloc>
inline HashTable<K, V, Alloc>::HashTable(HashTable&& other)
    : mKeys{other.mKeys}, mVals{other.mVals}, mCapacity{other.mCapacity},
      mSize{other.mSize}, mEntryAlloc{Move(other.mEntryAlloc)},
      mValAlloc{Move(other.mValAlloc)}
{
    other.mKeys = nullptr;
    other.mVals = nullptr;
    other.mCapacity = 0;
    other.mSize = 0;
}

template <typename K, typename V, typename Alloc>
inline HashTable<K, V, Alloc>& HashTable<K, V, Alloc>::operator=(
    const HashTable& other)
{
    if (&other != this)
    {
        Free();
        mEntryAlloc = other.mEntryAlloc;
        mValAlloc = other.mValAlloc;
        mCapacity = other.mCapacity;
        mSize = other.mSize;

        mKeys = mEntryAlloc.Allocate(mCapacity);
        mVals = mValAlloc.Allocate(mCapacity);

        for (usize i = 0; i < mCapacity; i++)
        {
            mKeys[i].present = other.mKeys[i].present;
            if (mKeys[i].present)
            {
                mEntryAlloc.Construct(&mKeys[i].key, other.mKeys[i].key);
                mValAlloc.Construct(&mVals[i], other.mVals[i]);
            }
        }
    }
    return *this;
}

template <typename K, typename V, typename Alloc>
inline HashTable<K, V, Alloc>& HashTable<K, V, Alloc>::operator=(
    HashTable&& other)
{
    if (&other != this)
    {
        Free();
        mKeys = other.mKeys;
        mVals = other.mVals;
        mCapacity = other.mCapacity;
        mSize = other.mSize;
        mEntryAlloc = Move(other.mEntryAlloc);
        mValAlloc = Move(other.mValAlloc);
        other.mKeys = nullptr;
        other.mVals = nullptr;
        other.mCapacity = 0;
        other.mSize = 0;
    }
    return *this;
}

template <typename K, typename V, typename Alloc>
inline HashTable<K, V, Alloc>::~HashTable()
{
    Free();
}

template <typename K, typename V, typename Alloc>
inline void HashTable<K, V, Alloc>::Free()
{
    for (usize i = 0; i < mCapacity; i++)
    {
        if (mKeys[i].present)
        {
            mEntryAlloc.Destroy(&mKeys[i].key);
            mValAlloc.Destroy(&mVals[i]);
        }
    }
    mEntryAlloc.Deallocate(mKeys, mCapacity);
    mValAlloc.Deallocate(mVals, mCapacity);
    mKeys = nullptr;
    mVals = nullptr;
    mCapacity = 0;
    mSize = 0;
}

template <typename K, typename V, typename Alloc>
inline void HashTable<K, V, Alloc>::Clear()
{
    for (usize i = 0; i < mCapacity; i++)
    {
        if (mKeys[i].present)
        {
            mEntryAlloc.Destroy(&mKeys[i].key);
            mValAlloc.Destroy(&mVals[i]);
            mKeys[i].present = false;
        }
    }
    mSize = 0;
}

template <typename K, typename V, typename Alloc>
inline Pair<typename HashTable<K, V, Alloc>::Iterator, bool32> HashTable<
    K, V, Alloc>::Insert(const K& key, const V& val)
{
    GrowIfNeeded();
    return InsertInternal(key, val);
}

template <typename K, typename V, typename Alloc>
template <typename... Args>
inline Pair<typename HashTable<K, V, Alloc>::Iterator, bool32> HashTable<
    K, V, Alloc>::TryEmplace(const K& key, Args&&... args)
{
    GrowIfNeeded();

    const u64 hash = Hash<K>{}(key);
    const u64 mask = mCapacity - 1;

    usize i;
    for (i = hash & mask; mKeys[i].present; i = (i + 1) & mask)
    {
        if (mKeys[i].key == key)
            return {Iterator{*this, i}, false};
    }

    mEntryAlloc.Construct(&mKeys[i].key, key);
    mKeys[i].present = true;
    mValAlloc.Construct(&mVals[i], Forward<Args>(args)...);
    mSize++;
    return {Iterator{*this, i}, true};
}

template <typename K, typename V, typename Alloc>
template <typename Ka, typename Va>
inline Pair<typename HashTable<K, V, Alloc>::Iterator, bool32> HashTable<
    K, V, Alloc>::InsertInternal(Ka&& key, Va&& val)
{
    const u64 hash = Hash<K>{}(key);
    const u64 mask = mCapacity - 1;

    usize i;
    for (i = hash & mask; mKeys[i].present; i = (i + 1) & mask)
    {
        if (mKeys[i].key == key)
        {
            mVals[i] = Forward<Va>(val);
            return {Iterator{*this, i}, false};
        }
    }

    mEntryAlloc.Construct(&mKeys[i].key, Forward<Ka>(key));
    mKeys[i].present = true;
    mValAlloc.Construct(&mVals[i], Forward<Va>(val));
    mSize++;
    return {Iterator{*this, i}, true};
}

template <typename K, typename V, typename Alloc>
inline typename HashTable<K, V, Alloc>::Iterator HashTable<K, V, Alloc>::Find(
    const K& key)
{
    auto it = const_cast<const HashTable*>(this)->Find(key);
    return {*this, it.mIndex};
}

template <typename K, typename V, typename Alloc>
inline typename HashTable<K, V, Alloc>::ConstIterator HashTable<
    K, V, Alloc>::Find(const K& key) const
{
    if (mSize == 0)
        return end();

    const u64 hash = Hash<K>{}(key);
    const u64 mask = mCapacity - 1;

    for (usize i = hash & mask; mKeys[i].present; i = (i + 1) & mask)
    {
        if (mKeys[i].key == key)
            return ConstIterator{*this, i};
    }

    return end();
}

template <typename K, typename V, typename Alloc>
inline void HashTable<K, V, Alloc>::GrowIfNeeded()
{
    constexpr u64 maxLoadFactor = 128;
    const u64 resizeThreshold = (maxLoadFactor * mCapacity) >> 8;
    if (mCapacity != 0 && mSize <= resizeThreshold)
        return;

    const usize oldCap = mCapacity;
    KeyEntry* oldKeys = mKeys;
    V* oldVals = mVals;

    mCapacity = mCapacity == 0 ? 8 : mCapacity << 1;
    mKeys = mEntryAlloc.Allocate(mCapacity);
    mVals = mValAlloc.Allocate(mCapacity);
    for (usize i = 0; i < mCapacity; i++)
        mKeys[i].present = false;
    mSize = 0;

    for (usize i = 0; i < oldCap; i++)
    {
        if (oldKeys[i].present)
        {
            InsertInternal(Move(oldKeys[i].key), Move(oldVals[i]));
            mEntryAlloc.Destroy(&oldKeys[i].key);
            mValAlloc.Destroy(&oldVals[i]);
        }
    }

    mEntryAlloc.Deallocate(oldKeys, oldCap);
    mValAlloc.Deallocate(oldVals, oldCap);
}

template <typename K, typename V, typename Alloc>
inline bool32 HashTable<K, V, Alloc>::Remove(const K& key)
{
    const u64 hash = Hash<K>{}(key);
    const u64 mask = mCapacity - 1;

    for (usize i = hash & mask; mKeys[i].present; i = (i + 1) & mask)
    {
        if (mKeys[i].key != key)
            continue;

        mEntryAlloc.Destroy(&mKeys[i].key);
        mKeys[i].present = false;
        mValAlloc.Destroy(&mVals[i]);

        for (usize j = (i + 1) & mask; mKeys[j].present; j = (j + 1) & mask)
        {
            const u64 ideal = Hash<K>{}(mKeys[j].key) & mask;
            if (((j - ideal + mCapacity) & mask) >=
                ((j - i + mCapacity) & mask))
            {
                mEntryAlloc.Construct(&mKeys[i].key, Move(mKeys[j].key));
                mKeys[i].present = true;
                mValAlloc.Construct(&mVals[i], Move(mVals[j]));
                mEntryAlloc.Destroy(&mKeys[j].key);
                mValAlloc.Destroy(&mVals[j]);
                mKeys[j].present = false;
                i = j;
            }
        }

        mSize--;
        return true;
    }
    return false;
}

template <typename K, typename V, typename Alloc>
inline V& HashTable<K, V, Alloc>::operator[](const K& key)
{
    if (mCapacity == 0)
        return (Insert(key, V{}).first)->second;

    const u64 hash = Hash<K>{}(key);
    const u64 mask = mCapacity - 1;

    usize i;
    for (i = hash & mask; mKeys[i].present; i = (i + 1) & mask)
    {
        if (mKeys[i].key == key)
            return mVals[i];
    }

    return (Insert(key, V{}).first)->second;
}
