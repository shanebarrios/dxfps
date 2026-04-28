#pragma once

#include "Core/Common.h"

namespace Platform
{

struct Info
{
    usize pageSize;
    float highResTimerPeriod;
};

inline Info gInfo;

void Init();

void Shutdown();

void PumpEvents();

[[noreturn]] void FatalExpr(const char* expr, const char* file,
                            const char* line);

int DebugPrintf(const char* fmt, ...);

int VDebugPrintf(const char* fmt, va_list args);

void* ReservePages(void* addr, size_t numBytes);

void* CommitAndReservePages(void* addr, size_t numBytes);

void* CommitReservedPages(void* addr, size_t numBytes);

bool FreePages(void* addr, size_t numBytes);

u64 ReadHighResTimer();

void GrabCursor(bool32 grabbed);

} // namespace Platform
