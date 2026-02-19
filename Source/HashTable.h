#pragma once

#include "Common.h"
#include <intrin.h>

template <typename T>
inline u64 HashU64(const T& val)
{
    constexpr u64 fnvOffsetBasis = 14695981039346656037ull;
    constexpr u64 fnvPrime = 1099511628211ull;

    const u8* bytes = reinterpret_cast<const u8*>(&val);
    u64 hash = fnvOffsetBasis;

    for (usize i = 0; i < sizeof(T); i++)
    {
        hash = hash ^ bytes[i];
        hash = hash * fnvPrime;
    }
    return hash;
}

template <typename K, typename V>
class HashTable
{
  public:
    explicit HashTable(usize capacityHint = 32);
    HashTable(const HashTable&);
    HashTable(HashTable&&);

    ~HashTable();

    HashTable& operator=(const HashTable&);
    HashTable& operator=(HashTable&&);

    usize Size() const { return mSize; }

    void Free();

    void Clear();

    void Insert(const K& key, const V& val);

    V* Get(const K& key);
    const V* Get(const K& key) const;

    bool32 Remove(const K& key);

    V& operator[](const K& key);

  private:
    void GrowIfNeeded();
    void InsertInternal(const K& key, const V& val);

  private:
    struct KeyEntry
    {
        K key;
        bool8 present;
    };
    KeyEntry* mKeys;
    V* mVals;
    usize mSize;
    usize mCapacity;
};

template <typename K, typename V>
inline HashTable<K, V>::HashTable(usize capacityHint)
{
    auto nextPow2 = [](usize x) -> usize {
    // Credit https://jameshfisher.com/2018/03/30/round-up-power-2/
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
    mKeys = new KeyEntry[initCapacity]{};
    mVals = new V[initCapacity]{};
    mCapacity = initCapacity;
    mSize = 0;
}

template <typename K, typename V>
inline HashTable<K, V>::HashTable(const HashTable& other)
{
    mCapacity = other.mCapacity;
    mSize = other.mSize;
    mKeys = new KeyEntry[mCapacity];
    mVals = new V[mCapacity];

    for (usize i = 0; i < mCapacity; i++)
    {
        mKeys[i] = other.mKeys[i];
        mVals[i] = other.mVals[i];
    }
}

template <typename K, typename V>
inline HashTable<K, V>::HashTable(HashTable&& other)
{
    mKeys = other.mKeys;
    mVals = other.mVals;
    mCapacity = other.mCapacity;
    mSize = other.mSize;
    other.mKeys = nullptr;
    other.mVals = nullptr;
}

template <typename K, typename V>
inline HashTable<K, V>& HashTable<K, V>::operator=(const HashTable& other)
{
    if (&other != this)
    {
        Free();
        mCapacity = other.mCapacity;
        mSize = other.mSize;
        mKeys = new KeyEntry[mCapacity];
        mVals = new V[mCapacity];

        for (usize i = 0; i < mCapacity; i++)
        {
            mKeys[i] = other.mKeys[i];
            mVals[i] = other.mVals[i];
        }
    }
    return *this;
}

template <typename K, typename V>
inline HashTable<K, V>& HashTable<K, V>::operator=(HashTable&& other)
{
    if (&other != this)
    {
        Free();
        mCapacity = other.mCapacity;
        mSize = other.mSize;
        mKeys = other.mKeys;
        mVals = other.mVals;
        other.mKeys = nullptr;
        other.mVals = nullptr;
    }
    return *this;
}

template <typename K, typename V>
inline HashTable<K, V>::~HashTable()
{
    Free();
}

template <typename K, typename V>
inline void HashTable<K, V>::HashTable::Free()
{
    delete[] mKeys;
    delete[] mVals;
    mKeys = nullptr;
    mVals = nullptr;
}

template <typename K, typename V>
inline void HashTable<K, V>::HashTable::Clear()
{
    for (usize i = 0; i < mCapacity; i++)
    {
        mKeys[i].present = false;
    }
    mSize = 0;
}

template <typename K, typename V>
inline void HashTable<K, V>::Insert(const K& key, const V& val)
{
    GrowIfNeeded();
    InsertInternal(key, val);
}

template <typename K, typename V>
inline void HashTable<K, V>::InsertInternal(const K& key, const V& val)
{
    const u64 hash = HashU64<K>(key);
    const u64 mask = mCapacity - 1;

    // Linear probing for now
    usize i;
    for (i = hash & mask; mKeys[i].present; i = (i + 1) & mask)
    {
        if (mKeys[i].key == key)
        {
            mVals[i] = val;
            return;
        }
    }

    mKeys[i].key = key;
    mKeys[i].present = true;
    mVals[i] = val;
    mSize++;
}

template <typename K, typename V>
inline V* HashTable<K, V>::Get(const K& key)
{
    return const_cast<V*>(static_cast<const HashTable*>(this)->Get(key));
}

template <typename K, typename V>
inline const V* HashTable<K, V>::Get(const K& key) const
{
    const u64 hash = HashU64<K>(key);
    const u64 mask = mCapacity - 1;

    for (usize i = hash & mask; mKeys[i].present; i = (i + 1) & mask)
    {
        if (mKeys[i].key == key)
            return &mVals[i];
    }

    return nullptr;
}

template <typename K, typename V>
inline void HashTable<K, V>::GrowIfNeeded()
{
    // 0.5 load for now
    constexpr u64 maxLoadFactor = 128;
    const u64 resizeThreshold = (maxLoadFactor * mCapacity) >> 8;
    if (mSize <= resizeThreshold)
        return;

    const usize oldCap = mCapacity;
    const KeyEntry* oldKeys = mKeys;
    const V* oldVals = mVals;

    mCapacity <<= 1;
    mKeys = new KeyEntry[mCapacity]{};
    mVals = new V[mCapacity]{};

    for (usize i = 0; i < oldCap; i++)
    {
        if (oldKeys[i].present)
        {
            InsertInternal(oldKeys[i].key, oldVals[i]);
        }
    }

    delete[] oldKeys;
    delete[] oldVals;
}

template <typename K, typename V>
inline bool32 HashTable<K, V>::Remove(const K& key)
{
    const u64 hash = HashU64<K>(key);
    const u64 mask = mCapacity - 1;

    for (usize i = hash & mask; mKeys[i].present; i = (i + 1) & mask)
    {
        if (mKeys[i].key != key)
            continue;

        mKeys[i] = {};
        mVals[i] = {};

        for (usize j = (i + 1) & mask; mKeys[j].present; j = (j + 1) & mask)
        {
            const u64 ideal = HashU64<K>(mKeys[j].key) & mask;
            if (((j - ideal + mCapacity) & mask) >=
                ((j - i + mCapacity) & mask))
            {
                mKeys[i] = mKeys[j];
                mVals[i] = mVals[j];
                mKeys[j] = {};
                mVals[j] = {};
                i = j;
            }
        }

        mSize--;
        return true;
    }
    return false;
}

template <typename K, typename V>
inline V& HashTable<K, V>::operator[](const K& key)
{
    const u64 hash = HashU64<K>(key);
    const u64 mask = mCapacity - 1;

    usize i;
    for (i = hash & mask; mKeys[i].present; i = (i + 1) & mask)
    {
        if (mKeys[i].key == key)
            return mVals[i];
    }

    // not found, insert

    GrowIfNeeded();

    mKeys[i].key = key;
    mKeys[i].present = true;
    mSize++;
    return mVals[i];
}
