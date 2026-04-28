#pragma once

#include "Lib/Array.h"
#include "Core/Common.h"
#include "Lib/DynArray.h"
#include "Lib/String.h"

// NOTE: This is very barebones
class FileSystem;
class ArenaAllocator;

enum FileMode : u32
{
    FileMode_Read = 1 << 0,
    FileMode_Write = 1 << 1
};

class File
{
  public:
    explicit File(const char* path, FileMode mode = FileMode_Read);
    File(const File&) = delete;
    File(File&&);
    ~File();

    File& operator=(const File&) = delete;
    File& operator=(File&&);

    struct ReadResult
    {
        bool32 success;
        u32 bytesRead;
    };

    ReadResult Read(void* buf, usize numBytes);

    usize GetSize() const { return mFileSize; }

    void* GetNativeHandle() { return mHandle; }

    bool32 EOF() const { return mEOF; }

    operator bool() const { return !mEOF; }
    bool operator!() const { return mEOF; }

    friend class FileSystem;

  protected:
    void* mHandle;
    u32 mModeFlags;
    bool32 mEOF = false;
    u64 mFileSize = 0;
};

class BufferedInFile : public File
{
  public:
    static constexpr usize BufferSize = 65536;

    explicit BufferedInFile(const char* path, ArenaAllocator& arena);

    ReadResult Read(void* buf, usize numBytes);

    BufferedInFile& GetLine(DynArray<char>& line);

  private:
    u64 mBufPos = 0;
    u64 mBufSize = 0;
    u64 mBufCapacity = 0;
    u8* mBuf = nullptr;
};

struct FileData
{
    void* mem;
    usize size;
};

class FileSystem
{
  public:
    static FileSystem& Get()
    {
        extern FileSystem gFileSystem;
        return gFileSystem;
    }
    void Init();
    void Shutdown();

    FileData ReadBinaryEntire(const char* fname, ArenaAllocator& arena);

  private:
};

inline FileSystem gFileSystem;
