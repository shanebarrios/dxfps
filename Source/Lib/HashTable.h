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

template <typename K, typename V> class HashTable
{
  public:
    class Iterator
    {
      public:
        struct ArrowProxy
        {
            Pair<const K&, V&> pair;
            Pair<const K&, V&>* operator->() { return &pair; }
        };

        Iterator(HashTable& table, usize index) : mTable{table}, mIndex{index}
        {
            NextAvailable();
        }

        Pair<const K&, V&> operator*()
        {
            return {mTable.mKeys[mIndex].key, mTable.mVals[mIndex]};
        }

        ArrowProxy operator->() { return ArrowProxy{**this}; }

        Iterator& operator++()
        {
            mIndex++;
            NextAvailable();
            return *this;
        }

        Iterator operator++(int)
        {
            Iterator tmp = *this;
            mIndex++;
            NextAvailable();
            return tmp;
        }

        bool operator==(const Iterator& other) const
        {
            return &mTable == &other.mTable && mIndex == other.mIndex;
        }

        bool operator!=(const Iterator& other) const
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
        HashTable& mTable;
        usize mIndex;
    };

    HashTable(usize capacityHint = 0);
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

    bool32 Remove(const K& key);

    V& operator[](const K& key);

  private:
    struct KeyEntry
    {
        K key;
        bool8 present;
    };

  public:
    Iterator begin() { return Iterator{*this, 0}; }
    Iterator end() { return Iterator{*this, mCapacity}; }

  private:
    void GrowIfNeeded();
    template <typename Ka, typename Va>
    Pair<Iterator, bool32> InsertInternal(Ka&& key, Va&& val);

  private:
    KeyEntry* mKeys;
    V* mVals;
    usize mSize;
    usize mCapacity;
};

template <typename K, typename V>
inline HashTable<K, V>::HashTable(usize capacityHint)
{
    if (!capacityHint)
    {
        mKeys = nullptr;
        mVals = nullptr;
        mSize = 0;
        mCapacity = 0;
        return;
    }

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
    mKeys =
        static_cast<KeyEntry*>(::operator new(sizeof(KeyEntry) * initCapacity));
    for (size_t i = 0; i < initCapacity; i++)
        mKeys[i].present = false;
    mVals = static_cast<V*>(::operator new(sizeof(V) * initCapacity));
    mCapacity = initCapacity;
    mSize = 0;
}

template <typename K, typename V>
inline HashTable<K, V>::HashTable(const HashTable& other)
{
    mCapacity = other.mCapacity;
    mSize = other.mSize;
    mKeys =
        static_cast<KeyEntry*>(::operator new(sizeof(KeyEntry) * mCapacity));
    mVals = static_cast<V*>(::operator new(sizeof(V) * mCapacity));

    for (usize i = 0; i < mCapacity; i++)
    {
        mKeys[i].present = other.mKeys[i].present;
        if (mKeys[i].present)
        {
            new (&mKeys[i].key) K{other.mKeys[i].key};
            new (&mVals[i]) V{other.mVals[i]};
        }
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
    other.mCapacity = 0;
    other.mSize = 0;
}

template <typename K, typename V>
inline HashTable<K, V>& HashTable<K, V>::operator=(const HashTable& other)
{
    if (&other != this)
    {
        Free();
        mCapacity = other.mCapacity;
        mSize = other.mSize;
        mKeys = static_cast<KeyEntry*>(
            ::operator new(sizeof(KeyEntry) * mCapacity));
        for (usize i = 0; i < mCapacity; i++)
            mKeys[i].present = false;
        mVals = static_cast<V*>(::operator new(sizeof(V) * mCapacity));

        for (usize i = 0; i < mCapacity; i++)
        {
            mKeys[i].present = other.mKeys[i].present;
            if (mKeys[i].present)
            {
                new (&mKeys[i].key) K{other.mKeys[i].key};
                new (&mVals[i]) V{other.mVals[i]};
            }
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
        other.mCapacity = 0;
        other.mSize = 0;
    }
    return *this;
}

template <typename K, typename V> inline HashTable<K, V>::~HashTable()
{
    Free();
}

template <typename K, typename V> inline void HashTable<K, V>::HashTable::Free()
{
    for (size_t i = 0; i < mCapacity; i++)
    {
        if (mKeys[i].present)
        {
            mKeys[i].key.~K();
            mVals[i].~V();
        }
    }
    ::operator delete(mKeys);
    ::operator delete(mVals);
    mKeys = nullptr;
    mVals = nullptr;
}

template <typename K, typename V>
inline void HashTable<K, V>::HashTable::Clear()
{
    for (usize i = 0; i < mCapacity; i++)
    {
        if (mKeys[i].present)
        {
            mKeys[i].key.~K();
            mVals[i].~V();
            mKeys[i].present = false;
        }
    }
    mSize = 0;
}

template <typename K, typename V>
inline Pair<typename HashTable<K, V>::Iterator, bool32> HashTable<K, V>::Insert(
    const K& key, const V& val)
{
    GrowIfNeeded();
    return InsertInternal(key, val);
}

template <typename K, typename V>
template <typename... Args>
inline Pair<typename HashTable<K, V>::Iterator, bool32> HashTable<
    K, V>::TryEmplace(const K& key, Args&&... args)
{
    GrowIfNeeded();

    const u64 hash = Hash<K>{}(key);
    const u64 mask = mCapacity - 1;

    usize i;
    for (i = hash & mask; mKeys[i].present; i = (i + 1) & mask)
    {
        if (mKeys[i].key == key)
        {
            return {Iterator{*this, i}, false};
        }
    }

    new (&mKeys[i].key) K{key};
    mKeys[i].present = true;
    new (&mVals[i]) V(Forward<Args>(args)...);
    mSize++;
    return {Iterator{*this, i}, true};
}

template <typename K, typename V>
template <typename Ka, typename Va>
inline Pair<typename HashTable<K, V>::Iterator, bool32> HashTable<
    K, V>::InsertInternal(Ka&& key, Va&& val)
{
    const u64 hash = Hash<K>{}(key);
    const u64 mask = mCapacity - 1;

    // Linear probing for now
    usize i;
    for (i = hash & mask; mKeys[i].present; i = (i + 1) & mask)
    {
        if (mKeys[i].key == key)
        {
            mVals[i] = Forward<Va>(val);
            return {Iterator{*this, i}, false};
        }
    }

    new (&mKeys[i].key) K{Forward<Ka>(key)};
    mKeys[i].present = true;
    new (&mVals[i]) V{Forward<Va>(val)};
    mSize++;
    return {Iterator{*this, i}, true};
}

template <typename K, typename V>
inline HashTable<K, V>::Iterator HashTable<K, V>::Find(const K& key)
{
    if (mSize == 0)
        return end();

    const u64 hash = Hash<K>{}(key);
    const u64 mask = mCapacity - 1;

    for (usize i = hash & mask; mKeys[i].present; i = (i + 1) & mask)
    {
        if (mKeys[i].key == key)
            return Iterator{*this, i};
    }

    return end();
}

template <typename K, typename V> inline void HashTable<K, V>::GrowIfNeeded()
{
    constexpr u64 maxLoadFactor = 128;
    const u64 resizeThreshold = (maxLoadFactor * mCapacity) >> 8;
    if (mCapacity != 0 && mSize <= resizeThreshold)
        return;

    const usize oldCap = mCapacity;
    KeyEntry* oldKeys = mKeys;
    V* oldVals = mVals;

    mCapacity = mCapacity == 0 ? 8 : mCapacity << 1;
    mKeys =
        static_cast<KeyEntry*>(::operator new(sizeof(KeyEntry) * mCapacity));
    mVals = static_cast<V*>(::operator new(sizeof(V) * mCapacity));
    for (usize i = 0; i < mCapacity; i++)
        mKeys[i].present = false;
    mSize = 0;

    for (usize i = 0; i < oldCap; i++)
    {
        if (oldKeys[i].present)
        {
            InsertInternal(Move(oldKeys[i].key), Move(oldVals[i]));
            oldKeys[i].key.~K();
            oldVals[i].~V();
        }
    }

    ::operator delete(oldKeys);
    ::operator delete(oldVals);
}

template <typename K, typename V>
inline bool32 HashTable<K, V>::Remove(const K& key)
{
    const u64 hash = Hash<K>{}(key);
    const u64 mask = mCapacity - 1;

    for (usize i = hash & mask; mKeys[i].present; i = (i + 1) & mask)
    {
        if (mKeys[i].key != key)
            continue;

        mKeys[i].key.~K();
        mKeys[i].present = false;
        mVals[i].~V();

        for (usize j = (i + 1) & mask; mKeys[j].present; j = (j + 1) & mask)
        {
            const u64 ideal = Hash<K>{}(mKeys[j].key) & mask;
            if (((j - ideal + mCapacity) & mask) >=
                ((j - i + mCapacity) & mask))
            {
                new (&mKeys[i].key) K{Move(mKeys[j].key)};
                mKeys[i].present = true;
                new (&mVals[i]) V{Move(mVals[j])};
                mKeys[j].key.~K();
                mVals[j].~V();
                mKeys[j].present = false;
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
    if (mCapacity == 0)
    {
        return (Insert(key, V{}).first)->second;
    }

    const u64 hash = Hash<K>{}(key);
    const u64 mask = mCapacity - 1;

    usize i;
    for (i = hash & mask; mKeys[i].present; i = (i + 1) & mask)
    {
        if (mKeys[i].key == key)
            return mVals[i];
    }

    // not found, insert
    return (Insert(key, V{}).first)->second;
}
