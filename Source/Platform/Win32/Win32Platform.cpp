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

int Printf(const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    const int written = VPrintf(fmt, args);
    va_end(args);
    return written;
}

int VPrintf(const char* fmt, va_list args)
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

Time GetTime()
{
    SYSTEMTIME st;
    GetSystemTime(&st);
    return Time{.year = st.wYear,
                .month = st.wMonth,
                .dow = st.wDayOfWeek,
                .day = st.wDay,
                .hour = st.wHour,
                .minute = st.wMinute,
                .second = st.wSecond,
                .milliseconds = st.wMilliseconds};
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
        for (int i = 0; i < 10; i++)
        {
            if (::ShowCursor(FALSE) < 0)
            {
                break;
            }
        }
    }
    else
    {
        ClipCursor(nullptr);
        for (int i = 0; i < 10; i++)
        {
            if (::ShowCursor(TRUE) >= 0)
            {
                break;
            }
        }
    }
}

int ReadFile(FileHandle handle, void* out, usize numBytes)
{
    DWORD bytesRead;
    const BOOL success = ::ReadFile(
        handle.ptr, out, static_cast<DWORD>(numBytes), &bytesRead, nullptr);

    if (!success)
    {
        // TODO: Log
        return -1;
    }

    return bytesRead;
}

int WriteFile(FileHandle handle, const void* data, usize numBytes)
{
    DWORD written;
    const BOOL success = ::WriteFile(
        handle.ptr, data, static_cast<DWORD>(numBytes), &written, nullptr);
    if (!success)
        return -1;
    return static_cast<int>(written);
}

usize GetFileSize(FileHandle handle)
{
    DWORD fileSizeHigh;
    const DWORD fileSizeLow = ::GetFileSize(handle.ptr, &fileSizeHigh);
    const usize size = (static_cast<usize>(fileSizeHigh) << 32) |
                       static_cast<usize>(fileSizeLow);
    return size;
}

FileHandle OpenFile(const char* path, int mode)
{
    DWORD access = 0;
    if (mode & FileMode_Read)
        access |= GENERIC_READ;
    if (mode & FileMode_Write)
        access |= GENERIC_WRITE;
    const HANDLE handle =
        CreateFileA(path, access, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                    FILE_ATTRIBUTE_NORMAL, nullptr);
    return {.ptr = handle};
}

void CloseFile(FileHandle handle)
{
    ::CloseHandle(handle.ptr);
}

bool32 FileHandle::IsValid() const
{
    return ptr != INVALID_HANDLE_VALUE;
}

usize GetExePath(char* out, usize bufSize)
{
    const DWORD length =
        GetModuleFileNameA(nullptr, out, static_cast<DWORD>(bufSize));
    return static_cast<usize>(length);
}

int EnumerateFiles(StringView path, DynArray<String>& outFiles)
{
    String searchPath = String{path}.AppendPath("*");

    WIN32_FIND_DATA ffd;
    HANDLE hFind;

    hFind = FindFirstFileA(searchPath.Data(), &ffd);
    if (hFind == INVALID_HANDLE_VALUE)
        return {};

    int fileCount = 0;

    do
    {
        if (!(ffd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
        {
            outFiles.Append(ffd.cFileName);
            fileCount++;
        }
    } while (FindNextFileA(hFind, &ffd) != 0);

    FindClose(hFind);

    return fileCount;
}

} // namespace Platform
