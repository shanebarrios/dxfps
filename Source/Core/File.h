#pragma once

#include "Lib/DynArray.h"
#include "Lib/Span.h"
#include "Lib/String.h"
#include "Lib/Types.h"
#include "Platform/Platform.h"

// NOTE: This is very barebones
class FileSystem;
class Arena;

enum FileMode : u32
{
    FileMode_Read = 1 << 0,
    FileMode_Write = 1 << 1
};

class File
{
  public:
    virtual ~File() = default;

    virtual int Read(void* buf, usize numBytes) = 0;

    virtual int Write(const void* data, usize numBytes) = 0;

    template <typename T> Optional<T> Read()
    {
        T value;
        if (Read(&value, sizeof(T)) > 0)
            return value;
        else
            return {};
    }

    virtual bool32 GetLine(String& line) = 0;

    virtual void Flush() = 0;

    usize GetSize() const { return mFileSize; }

    virtual bool32 EOF() const = 0;

    StringView GetName() const { return mName; }

    StringView GetPath() const { return mPath; }

    operator bool() const { return !EOF(); }
    bool operator!() const { return EOF(); }

    friend class FileSystem;

  protected:
    String mName = {};
    String mPath = {};
    u64 mFileSize = 0;
};

class BufferedFile : public File
{
  public:
    static constexpr usize BufCapacity = 4096;

    ~BufferedFile() override;

    int Read(void* buf, usize size) override;

    int Write(const void* data, usize size) override;

    void Flush() override;

    bool32 GetLine(String& line) override;

    bool32 EOF() const override { return mEOF; }

    friend class FileSystem;

  private:
    Platform::FileHandle mHandle{};
    bool32 mEOF = false;
    bool32 mWriteActive = false;
    u32 mModeFlags = 0;
    usize mBufPos = 0;
    usize mBufSize = 0;
    u8 mBuf[BufCapacity];
};

struct FileData
{
    void* mem;
    usize size;
};

class FileSystem
{
  public:
    class DirEntry
    {
      public:
        bool32 IsRegularFile() const
        {
            return mType == Platform::DirEntryType::RegularFile;
        }

        bool32 IsDirectory() const
        {
            return mType == Platform::DirEntryType::Directory;
        }

        const String& GetPath() const { return mPath; }

        friend class DirIterator;
        friend class FileSystem;

      private:
        String mPath;
        Platform::DirEntryType mType;
    };

    class DirIterator
    {
      public:
        const DirEntry& operator*() const { return mCur; }

        DirIterator& operator++();

        bool operator==(const DirIterator& other) const
        {
            return Platform::DirIterateEq(mPlatIterator, other.mPlatIterator);
        }

        bool operator!=(const DirIterator& other) const
        {
            return !(*this == other);
        }

        friend class FileSystem;

      private:
        explicit DirIterator(StringView path = {});

      private:
        DirEntry mCur;
        Platform::DirIterator mPlatIterator;
    };

    class RecursiveDirIterator
    {
      public:
        const DirEntry& operator*() const { return mCur; }

        RecursiveDirIterator& operator++();

        bool operator==(const RecursiveDirIterator& other) const
        {
            return mStack.Empty() && other.mStack.Empty();
        }
        bool operator!=(const RecursiveDirIterator& other) const
        {
            return !(*this == other);
        }

        friend class FileSystem;

      private:
        explicit RecursiveDirIterator(StringView path = {});

        void SetCurFromEntry(const Platform::DirEntry& entry);

      private:
        struct Level
        {
            Platform::DirIterator platIt;
            String relativePath;
        };

        DirEntry mCur;
        String mBasePath;
        DynArray<Level> mStack;
    };

    class DirRange
    {
      public:
        DirIterator begin() const { return DirIterator{mPath}; }
        DirIterator end() const { return DirIterator{}; }

        friend class FileSystem;

      private:
        DirRange(StringView path) : mPath{path} {}

        String mPath;
    };

    class RecursiveDirRange
    {
      public:
        RecursiveDirIterator begin() const
        {
            return RecursiveDirIterator{mPath};
        }
        RecursiveDirIterator end() const { return RecursiveDirIterator{}; }
        friend class FileSystem;

      private:
        RecursiveDirRange(StringView path) : mPath{path} {}
        String mPath;
    };

    void Init();
    void Shutdown();

    FileData ReadBinaryEntire(StringView relativePath, Arena& arena);

    File* OpenFileRead(StringView relativePath);
    File* OpenFileWrite(StringView relativePath);
    File* OpenFile(StringView relativePath, FileMode mode);

    void Close(File* file);

    bool32 CreateDirectory(StringView relativePath,
                           bool32 createIntermediate = true);

    DirRange IterateDir(StringView relativePath) const;
    RecursiveDirRange IterateDirRecursive(StringView relativePath) const;

  private:
    String mBasePath{};
    DynArray<String> mSearchPaths{};
};

inline FileSystem gFileSystem;
