#pragma once

#include "Common.h"

// NOTE: This is very barebones
class FileSystem;

class File
{
  public:
    ~File();

    struct ReadResult
    {
        bool32 success;
        u32 bytesRead;
    };

    ReadResult Read(void* buf, usize numBytes);

    usize GetSize() const { return mFileSize; }

    void* GetNativeHandle() { return mHandle; }

    friend class FileSystem;

  private:
    void* mHandle;
    // TODO: this would become flags later
    u32 mModeFlags;
    u64 mFileSize;
};

struct FileData
{
    void* mem;
    usize size;
};

class ArenaAllocator;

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

    File OpenFileRead(const char* path);

    FileData ReadBinaryEntire(const char* fname, ArenaAllocator& arena);

  private:
};

inline FileSystem gFileSystem;
