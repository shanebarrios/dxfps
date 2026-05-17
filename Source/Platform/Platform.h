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
    operator bool() const { return IsValid(); }
    bool operator!() const { return !IsValid(); }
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

int Printf(const char* fmt, ...);

int VPrintf(const char* fmt, va_list args);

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

// This could take a templated out iterator instead (could create my own back
// inserter), but that would be a lot of work.
// Instead, this just appends to a dynamic array, and returns the number of
// files
int EnumerateFiles(StringView path, DynArray<String>& outFiles);

} // namespace Platform
