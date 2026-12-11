#pragma once

#include "Lib/DynArray.h"
#include "Lib/Span.h"
#include "Lib/String.h"
#include "Lib/Types.h"

namespace Platform
{

struct FileHandle
{
    void* ptr;
    bool32 IsValid() const;
    explicit operator bool() const { return IsValid(); }
    bool operator!() const { return !IsValid(); }
};

enum class DirEntryType
{
    Invalid,
    RegularFile,
    Directory,
    Other
};

struct DirEntry
{
    char name[260];
    DirEntryType type;

    bool32 IsValid() const { return type != DirEntryType::Invalid; }
    explicit operator bool() const { return IsValid(); }
    bool operator!() const { return !IsValid(); }
};

struct DirIterator
{
    u8 opaque[128];
};

struct Time
{
    int year;
    int month;
    int dow;
    int day;
    int hour;
    int minute;
    int second;
    int milliseconds;
};

struct Info
{
    usize pageSize;
    float highResTimerPeriod;
};

enum FileMode
{
    FileMode_None = (1 << 0),
    FileMode_Read = (1 << 1),
    FileMode_Write = (1 << 2)
};

inline Info gInfo;

void Init();

void Shutdown();

void PumpEvents();

[[noreturn]] void FatalExpr(const char* expr, const char* file,
                            const char* line);

int Print(const char* str);

void* ReservePages(void* addr, size_t numBytes);

void* CommitAndReservePages(void* addr, size_t numBytes);

void* CommitReservedPages(void* addr, size_t numBytes);

bool FreePages(void* addr, size_t numBytes);

u64 ReadHighResTimer();

Time GetTime();

void GrabCursor(bool32 grabbed);

int ReadFile(FileHandle handle, void* out, usize numBytes);

int WriteFile(FileHandle handle, const void* data, usize numBytes);

usize GetFileSize(FileHandle handle);

FileHandle OpenFile(const char* path, int mode);
void CloseFile(FileHandle handle);

usize GetExePath(char* out, usize bufSize);

usize GetCWD(char* out, usize bufSize);

DirEntry IterateFolderBegin(DirIterator* outIter, const char* path);

DirEntry IterateFolderNext(DirIterator* iter);

void IterateFolderEnd(DirIterator* iter);

enum class CreateDirResult
{
    Success = 0,
    AlreadyExists,
    NotFound
};

CreateDirResult CreateDir(const char* name);

bool DirIterateEq(const DirIterator& it1, const DirIterator& it2);

void ToWide(const char* src, wchar_t* dst, usize dstSize);

RectInt GetPreferredDisplayRect();

} // namespace Platform
