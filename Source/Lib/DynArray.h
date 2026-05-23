#pragma once

#include "Lib/Assert.h"
#include "Lib/Types.h"
#include "Lib/Utility.h"

template <typename T, typename Alloc = Allocator<T>> class DynArray
{
  public:
    using Iterator = T*;
    using ConstIterator = const T*;

    DynArray() : DynArray{Alloc{}} {}
    explicit DynArray(const Alloc& alloc);
    ~DynArray();
    explicit DynArray(usize size, const Alloc& alloc = Alloc{});
    DynArray(usize size, const T& val, const Alloc& alloc = Alloc{});
    DynArray(const DynArray& other);
    DynArray(DynArray&& other);

    DynArray& operator=(const DynArray& other);
    DynArray& operator=(DynArray&& other);

    usize Size() const { return mSize; }

    bool32 Empty() const { return !mSize; }

    T* Data() { return mData; }

    const T* Data() const { return mData; }

    void Clear();

    void PopBack();

    void Reserve(usize newCapacity);

    void Resize(usize newSize);

    void Append(const T& val);
    void Append(T&& val);

    template <typename It> void Append(ConstIterator pos, It first, It last);

    void Fill(const T& val);

    T& Front() { return mData[0]; }
    const T& Front() const { return mData[0]; }
    T& Back() { return mData[mSize - 1]; }
    const T& Back() const { return mData[mSize - 1]; }

    template <typename... Args> void AppendInPlace(Args&&... args);

    Iterator Erase(Iterator first, Iterator last);

    T& operator[](usize i);
    const T& operator[](usize i) const;

    Iterator begin() { return mData; }
    Iterator end() { return mData + mSize; }

    ConstIterator begin() const { return mData; }
    ConstIterator end() const { return mData + mSize; }

  private:
    void DestroyElements();
    void DestroyAndFreeElements();
    void Grow(usize newCapacity);
    void GrowIfNeeded();

  private:
    T* mData;
    usize mCapacity;
    usize mSize;
    [[msvc::no_unique_address]] Alloc mAlloc;
};

namespace Pmr
{
template <typename T> using DynArray = DynArray<T, PolymorphicAllocator<T>>;
}

template <typename T, typename Alloc>
DynArray<T, Alloc>::DynArray(const Alloc& alloc)
    : mData{nullptr}, mCapacity{0}, mSize{0}, mAlloc{alloc}
{
}

template <typename T, typename Alloc>
DynArray<T, Alloc>::DynArray(usize size, const Alloc& alloc) : mAlloc{alloc}
{
    mData = static_cast<T*>(mAlloc.Allocate(size * sizeof(T)));
    if constexpr (!IsTriviallyConstructible<T>::Value)
        for (usize i = 0; i < size; i++)
            mAlloc.Construct(mData + i);
    else
        memset(mData, 0, size * sizeof(T));
    mCapacity = size;
    mSize = size;
}

template <typename T, typename Alloc>
DynArray<T, Alloc>::DynArray(usize size, const T& val, const Alloc& alloc)
    : mAlloc{alloc}
{
    mData = static_cast<T*>(mAlloc.Allocate(size * sizeof(T)));
    for (usize i = 0; i < size; i++)
        mAlloc.Construct(mData + i, val);
    mCapacity = size;
    mSize = size;
}

template <typename T, typename Alloc>
DynArray<T, Alloc>::DynArray(const DynArray& other)
    : mCapacity{other.mSize}, mSize{other.mSize}, mAlloc{other.mAlloc}
{
    mData = static_cast<T*>(mAlloc.Allocate(mCapacity * sizeof(T)));
    CopyRange(mData, other.mData, mSize);
}

template <typename T, typename Alloc>
DynArray<T, Alloc>::DynArray(DynArray&& other)
    : mData{other.mData}, mCapacity{other.mCapacity}, mSize{other.mSize},
      mAlloc{Move(other.mAlloc)}
{
    other.mData = nullptr;
    other.mCapacity = 0;
    other.mSize = 0;
}

template <typename T, typename Alloc> DynArray<T, Alloc>::~DynArray<T, Alloc>()
{
    DestroyAndFreeElements();
}

template <typename T, typename Alloc>
DynArray<T, Alloc>& DynArray<T, Alloc>::operator=(
    const DynArray<T, Alloc>& other)
{
    if (&other == this)
        return *this;

    DestroyElements();
    if (mCapacity < other.mSize || mAlloc != other.mAlloc)
    {
        mAlloc.Deallocate(mData, mCapacity);
        mAlloc = other.mAlloc;
        mData = static_cast<T*>(mAlloc.Allocate(other.mSize * sizeof(T)));
        mCapacity = other.mSize;
    }
    else
    {
        mAlloc = other.mAlloc;
    }
    mSize = other.mSize;
    CopyRange(mData, other.mData, mSize);

    return *this;
}

template <typename T, typename Alloc>
DynArray<T, Alloc>& DynArray<T, Alloc>::operator=(DynArray<T, Alloc>&& other)
{
    if (&other == this)
        return *this;

    DestroyAndFreeElements();
    mData = other.mData;
    mCapacity = other.mCapacity;
    mSize = other.mSize;
    mAlloc = Move(other.mAlloc);
    other.mData = nullptr;
    other.mCapacity = 0;
    other.mSize = 0;

    return *this;
}

template <typename T, typename Alloc> void DynArray<T, Alloc>::Clear()
{
    DestroyElements();
    mSize = 0;
}

template <typename T, typename Alloc> void DynArray<T, Alloc>::PopBack()
{
    mAlloc.Destroy(&mData[mSize - 1]);
    mSize--;
}

template <typename T, typename Alloc>
void DynArray<T, Alloc>::Reserve(usize newCapacity)
{
    if (newCapacity <= mCapacity)
        return;
    T* newData = static_cast<T*>(mAlloc.Allocate(newCapacity * sizeof(T)));
    MoveRange(newData, mData, mSize);
    mAlloc.Deallocate(mData, mCapacity);
    mData = newData;
    mCapacity = newCapacity;
}

template <typename T, typename Alloc>
void DynArray<T, Alloc>::Resize(usize newSize)
{
    ASSERT(newSize > 0);
    // Handles reduction in size
    if constexpr (!IsTriviallyDestructible<T>::Value)
        for (usize i = newSize; i < mSize; i++)
            mAlloc.Destroy(&mData[i]);
    if (newSize > mCapacity)
    {
        Grow(newSize);
    }
    // Handles increase in size
    if constexpr (!IsTriviallyConstructible<T>::Value)
        for (usize i = mSize; i < newSize; i++)
            mAlloc.Construct(mData + i);
    mSize = newSize;
}

template <typename T, typename Alloc>
void DynArray<T, Alloc>::Append(const T& val)
{
    GrowIfNeeded();
    mAlloc.Construct(&mData[mSize++], val);
}

template <typename T, typename Alloc> void DynArray<T, Alloc>::Append(T&& val)
{
    GrowIfNeeded();
    mAlloc.Construct(&mData[mSize++], Move(val));
}
template <typename T, typename Alloc>
template <typename It>
void DynArray<T, Alloc>::Append(ConstIterator pos, It first, It last)
{
    ASSERT(false);
    // TODO:
}

template <typename T, typename Alloc>
template <typename... Args>
void DynArray<T, Alloc>::AppendInPlace(Args&&... args)
{
    GrowIfNeeded();
    mAlloc.Construct(&mData[mSize++], Forward<Args>(args)...);
}

template <typename T, typename Alloc>
DynArray<T, Alloc>::Iterator DynArray<T, Alloc>::Erase(Iterator first,
                                                       Iterator last)
{
    const usize n = last - first;
    const usize offset = first - begin();

    for (; first != last; first++)
    {
        T* val = &(*first);
        mAlloc.Destroy(val);
        if (first + n < end())
        {
            mAlloc.Construct(val, Move(*(first + n)));
            mAlloc.Destroy(first + n);
        }
    }
    mSize -= n;
    return begin() + offset;
}

template <typename T, typename Alloc>
void DynArray<T, Alloc>::Fill(const T& val)
{
    for (usize i = 0; i < mSize; i++)
    {
        mData[i] = val;
    }
}

template <typename T, typename Alloc> T& DynArray<T, Alloc>::operator[](usize i)
{
    ASSERT(i < mSize);
    return mData[i];
}

template <typename T, typename Alloc>
const T& DynArray<T, Alloc>::operator[](usize i) const
{
    ASSERT(i < mSize);
    return mData[i];
}

template <typename T, typename Alloc>
void DynArray<T, Alloc>::Grow(usize newCapacity)
{
    ASSERT(newCapacity > mCapacity);
    T* newData = mAlloc.Allocate(newCapacity * sizeof(T));
    MoveRange(newData, mData, mSize);
    mAlloc.Deallocate(mData, mCapacity);
    mCapacity = newCapacity;
    mData = newData;
}

template <typename T, typename Alloc> void DynArray<T, Alloc>::GrowIfNeeded()
{
    if (mCapacity == 0)
        Grow(8);
    else if (mSize >= mCapacity)
        // 2x growth factor
        Grow(mCapacity * 2);
}

template <typename T, typename Alloc> void DynArray<T, Alloc>::DestroyElements()
{
    // Conditional might not be necessary, compiler might optimize away ~T()
    if constexpr (!IsTriviallyDestructible<T>::Value)
        for (usize i = 0; i < mSize; i++)
            mAlloc.Destroy(&mData[i]);
}

template <typename T, typename Alloc>
void DynArray<T, Alloc>::DestroyAndFreeElements()
{
    DestroyElements();
    mAlloc.Deallocate(mData, mCapacity);
}
