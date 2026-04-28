#include "Core/Events.h"
#include "Platform/Platform.h"

#include "Platform/Win32/Win32Common.h"
#include <cstdio>

namespace Platform
{

void Init()
{
    HR_CHECK(CoInitializeEx(nullptr, COINITBASE_MULTITHREADED));

    SYSTEM_INFO si;
    GetSystemInfo(&si);
    gInfo.pageSize = si.dwPageSize;
    LARGE_INTEGER frequency;
    QueryPerformanceFrequency(&frequency);
    gInfo.highResTimerPeriod = 1.0f / static_cast<float>(frequency.QuadPart);
}

void Shutdown()
{
    CoUninitialize();
}

void PumpEvents()
{
    MSG msg;
    while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE) > 0)
    {
        if (msg.message == WM_QUIT)
        {
            gEventSystem.QueueQuitEvent();
            break;
        }
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
}

int DebugPrintf(const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    const int written = VDebugPrintf(fmt, args);
    va_end(args);
    return written;
}

int VDebugPrintf(const char* fmt, va_list args)
{
    char buf[1024];
    const int written = vsnprintf(buf, sizeof(buf), fmt, args);
    OutputDebugStringA(buf);
    return written;
}

void* ReservePages(void* addr, size_t numBytes)
{
    return VirtualAlloc(addr, numBytes, MEM_RESERVE, PAGE_READWRITE);
}

void* CommitAndReservePages(void* addr, size_t numBytes)
{
    return VirtualAlloc(addr, numBytes, MEM_COMMIT | MEM_RESERVE,
                        PAGE_READWRITE);
}

void* CommitReservedPages(void* addr, size_t numBytes)
{
    return VirtualAlloc(addr, numBytes, MEM_COMMIT, PAGE_READWRITE);
}

bool FreePages(void* addr, [[maybe_unused]] size_t numBytes)
{
    return VirtualFree(addr, 0, MEM_RELEASE);
}

u64 ReadHighResTimer()
{
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return counter.QuadPart;
}

void GrabCursor(bool32 grabbed)
{
    if (grabbed)
    {
        RECT rect;
        GetClientRect(gWin32.mainHwnd, &rect);
        MapWindowPoints(gWin32.mainHwnd, nullptr,
                        reinterpret_cast<LPPOINT>(&rect), 2);
        ClipCursor(&rect);
        ShowCursor(FALSE);
    }
    else
    {
        ClipCursor(nullptr);
        ShowCursor(TRUE);
    }
}

} // namespace Platform
