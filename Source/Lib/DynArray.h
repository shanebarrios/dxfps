#pragma once

#include "Lib/Assert.h"
#include "Lib/Types.h"
#include "Lib/Utility.h"

template <typename T> class DynArray
{
  public:
    using Iterator = T*;
    using ConstIterator = const T*;

    DynArray();
    ~DynArray();
    explicit DynArray(usize size);
    DynArray(usize size, const T& val);
    DynArray(const DynArray& other);
    DynArray(DynArray&& other);

    DynArray& operator=(const DynArray& other);
    DynArray& operator=(DynArray&& other);

    usize Size() const { return mSize; }

    bool32 Empty() const { return !mSize; }

    T* Data() { return mData; }

    const T* Data() const { return mData; }

    void Clear();

    void Reserve(usize newCapacity);

    void Resize(usize newSize);

    void Append(const T& val);
    void Append(T&& val);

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
};

template <typename T>
DynArray<T>::DynArray() : mData{nullptr}, mCapacity{0}, mSize{0}
{
}

template <typename T> DynArray<T>::DynArray(usize size)
{
    mData = static_cast<T*>(::operator new(size * sizeof(T)));
    if constexpr (!IsTriviallyConstructible<T>::Value)
        for (usize i = 0; i < size; i++)
            ::new (mData + i) T{};
    else
        memset(mData, 0, size * sizeof(T));
    mCapacity = size;
    mSize = size;
}

template <typename T> DynArray<T>::DynArray(usize size, const T& val)
{
    mData = static_cast<T*>(::operator new(size * sizeof(T)));
    for (usize i = 0; i < size; i++)
        ::new (mData + i) T(val);
    mCapacity = size;
    mSize = size;
}

template <typename T>
DynArray<T>::DynArray(const DynArray& other)
    : mCapacity{other.mSize}, mSize{other.mSize}
{
    mData = static_cast<T*>(::operator new(mCapacity * sizeof(T)));
    CopyRange(mData, other.mData, mSize);
}

template <typename T>
DynArray<T>::DynArray(DynArray&& other)
    : mData{other.mData}, mCapacity{other.mCapacity}, mSize{other.mSize}
{
    other.mData = nullptr;
    other.mCapacity = 0;
    other.mSize = 0;
}

template <typename T> DynArray<T>::~DynArray<T>()
{
    DestroyAndFreeElements();
}

template <typename T>
DynArray<T>& DynArray<T>::operator=(const DynArray<T>& other)
{
    if (&other == this)
        return *this;

    DestroyElements();
    if (mCapacity < other.mSize)
    {
        ::operator delete(mData);
        mData = static_cast<T*>(::operator new(other.mSize * sizeof(T)));
        mCapacity = other.mSize;
    }
    mSize = other.mSize;
    CopyRange(mData, other.mData, mSize);

    return *this;
}

template <typename T> DynArray<T>& DynArray<T>::operator=(DynArray<T>&& other)
{
    if (&other == this)
        return *this;

    DestroyAndFreeElements();
    mData = other.mData;
    mCapacity = other.mCapacity;
    mSize = other.mSize;
    other.mData = nullptr;
    other.mCapacity = 0;
    other.mSize = 0;

    return *this;
}

template <typename T> void DynArray<T>::Clear()
{
    DestroyElements();
    mSize = 0;
}

template <typename T> void DynArray<T>::Reserve(usize newCapacity)
{
    if (newCapacity <= mCapacity)
        return;
    T* newData = static_cast<T*>(::operator new(newCapacity * sizeof(T)));
    MoveRange(newData, mData, mSize);
    ::operator delete(mData);
    mData = newData;
    mCapacity = newCapacity;
}

template <typename T> void DynArray<T>::Resize(usize newSize)
{
    ASSERT(newSize > 0);
    // Handles reduction in size
    if constexpr (!IsTriviallyDestructible<T>::Value)
        for (usize i = newSize; i < mSize; i++)
            mData[i].~T();
    if (newSize > mCapacity)
    {
        Grow(newSize);
    }
    // Handles increase in size
    if constexpr (!IsTriviallyConstructible<T>::Value)
        for (usize i = mSize; i < newSize; i++)
            ::new (mData + i) T{};
    mSize = newSize;
}

template <typename T> void DynArray<T>::Append(const T& val)
{
    GrowIfNeeded();
    new (&mData[mSize++]) T(val);
}

template <typename T> void DynArray<T>::Append(T&& val)
{
    GrowIfNeeded();
    new (&mData[mSize++]) T(Move(val));
}

template <typename T>
template <typename... Args>
void DynArray<T>::AppendInPlace(Args&&... args)
{
    GrowIfNeeded();
    ::new (mData + mSize) T(Forward<Args>(args)...);
    mSize++;
}

template <typename T>
DynArray<T>::Iterator DynArray<T>::Erase(Iterator first,
                                         Iterator last)
{
    const usize n = last - first;
    const usize offset = first - begin();

    for (; first != last; first++)
    {
        T* val = &(*first);
        val->~T();
        if (first + n < end())
        {
            ::new (val) T(Move(*(first + n)));
            (first + n)->~T();
        }
    }
    mSize -= n;
    return begin() + offset;
}

template <typename T> void DynArray<T>::Fill(const T& val)
{
    for (usize i = 0; i < mSize; i++)
    {
        mData[i] = val;
    }
}

template <typename T> T& DynArray<T>::operator[](usize i)
{
    ASSERT(i < mSize);
    return mData[i];
}

template <typename T> const T& DynArray<T>::operator[](usize i) const
{
    ASSERT(i < mSize);
    return mData[i];
}

template <typename T> void DynArray<T>::Grow(usize newCapacity)
{
    ASSERT(newCapacity > mCapacity);
    T* newData = static_cast<T*>(::operator new(newCapacity * sizeof(T)));
    MoveRange(newData, mData, mSize);
    ::operator delete(mData);
    mCapacity = newCapacity;
    mData = newData;
}

template <typename T> void DynArray<T>::GrowIfNeeded()
{
    if (mCapacity == 0)
        Grow(8);
    else if (mSize >= mCapacity)
        // 1.5 growth factor
        Grow(mCapacity * 2);
}

template <typename T> void DynArray<T>::DestroyElements()
{
    // Conditional might not be necessary, compiler might optimize away ~T()
    if constexpr (!IsTriviallyDestructible<T>::Value)
        for (usize i = 0; i < mSize; i++)
            mData[i].~T();
}

template <typename T> void DynArray<T>::DestroyAndFreeElements()
{
    DestroyElements();
    ::operator delete(mData);
}
