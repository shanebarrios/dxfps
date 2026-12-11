#include "Core/Events.h"
#include "Core/Logger.h"
#include "Platform/Platform.h"
#include "Platform/Win32/Win32Common.h"

namespace Platform
{

static usize Win32ConvertErrMsg(DWORD code, char* buf, usize bufSize)
{
    const DWORD size = FormatMessageA(
        FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, nullptr,
        code, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), buf,
        static_cast<DWORD>(bufSize), nullptr);

    return static_cast<usize>(size);
}

void Init()
{
    HR_CHECK(CoInitializeEx(nullptr, COINITBASE_MULTITHREADED));

    SYSTEM_INFO si;
    GetSystemInfo(&si);
    gInfo.pageSize = si.dwPageSize;
    LARGE_INTEGER frequency;
    QueryPerformanceFrequency(&frequency);
    gInfo.highResTimerPeriod = 1.0f / static_cast<float>(frequency.QuadPart);
    gWin32.hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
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

int Print(const char* str)
{
    DWORD written = static_cast<DWORD>(StrLen(str));
    OutputDebugStringA(str);

    if (gWin32.hConsole != INVALID_HANDLE_VALUE && gWin32.hConsole != nullptr)
    {
        WriteConsoleA(gWin32.hConsole, str, written, &written, nullptr);
    }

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
    GetLocalTime(&st);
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

    DWORD flags = OPEN_EXISTING;
    // Only case where we should create a new file is if we are just writing
    if ((mode & FileMode_Write) && !(mode & FileMode_Read))
        flags = CREATE_ALWAYS;

    const HANDLE handle = CreateFileA(path, access, FILE_SHARE_READ, nullptr,
                                      flags, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (handle == INVALID_HANDLE_VALUE)
    {
        const DWORD err = GetLastError();
        char buf[256];
        Win32ConvertErrMsg(err, buf, 256);
        Print("Win32 failed to open file: ");
        Print(buf);
        Print("\n");
    }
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

usize GetCWD(char* out, usize bufSize)
{
    const DWORD length = GetCurrentDirectory(static_cast<DWORD>(bufSize), out);
    return static_cast<usize>(length);
}

struct Win32DirIterator
{
    HANDLE hFind;
};

static_assert(sizeof(Win32DirIterator) <= sizeof(DirIterator));

static DirEntry Win32MakeDirEntry(Win32DirIterator* iterator,
                                  WIN32_FIND_DATA& ffd)
{
    while (strcmp(ffd.cFileName, ".") == 0 || strcmp(ffd.cFileName, "..") == 0)
    {
        if (!FindNextFileA(iterator->hFind, &ffd))
        {
            iterator->hFind = nullptr;
            return {};
        }
    }

    DirEntry entry{};
    strcpy(entry.name, ffd.cFileName);
    entry.type = DirEntryType::Other;
    if (ffd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
        entry.type = DirEntryType::Directory;
    else if (!(ffd.dwFileAttributes & FILE_ATTRIBUTE_DEVICE))
        entry.type = DirEntryType::RegularFile;

    return entry;
}

DirEntry IterateFolderBegin(DirIterator* outIter, const char* path)
{
    auto* win32It = reinterpret_cast<Win32DirIterator*>(outIter->opaque);
    win32It->hFind = nullptr;

    if (!path)
        return {};

    char pattern[1024];
    FormatTo<"{}/*">(pattern, sizeof(pattern), path);

    WIN32_FIND_DATA ffd;
    win32It->hFind = FindFirstFileA(pattern, &ffd);
    if (win32It->hFind == INVALID_HANDLE_VALUE)
    {
        win32It->hFind = nullptr;
        return {};
    }

    return Win32MakeDirEntry(win32It, ffd);
}

DirEntry IterateFolderNext(DirIterator* iter)
{
    auto* win32It = reinterpret_cast<Win32DirIterator*>(iter->opaque);

    WIN32_FIND_DATA ffd;
    if (!FindNextFileA(win32It->hFind, &ffd))
    {
        win32It->hFind = nullptr;
        return {};
    }

    return Win32MakeDirEntry(win32It, ffd);
}

void IterateFolderEnd(DirIterator* iter)
{
    auto* win32It = reinterpret_cast<Win32DirIterator*>(iter->opaque);
    if (win32It->hFind != nullptr)
        FindClose(win32It->hFind);
    win32It->hFind = nullptr;
}

CreateDirResult CreateDir(const char* name)
{
    const BOOL success = CreateDirectoryA(name, nullptr);
    if (success)
        return CreateDirResult::Success;
    const DWORD err = GetLastError();
    if (err == ERROR_ALREADY_EXISTS)
        return CreateDirResult::AlreadyExists;
    return CreateDirResult::NotFound;
}

bool DirIterateEq(const DirIterator& it1, const DirIterator& it2)
{
    const auto& win32It1 =
        *reinterpret_cast<const Win32DirIterator*>(it1.opaque);
    const auto& win32It2 =
        *reinterpret_cast<const Win32DirIterator*>(it2.opaque);

    return win32It1.hFind == win32It2.hFind;
}

void ToWide(const char* src, wchar_t* dst, usize dstSize)
{
    MultiByteToWideChar(CP_UTF8, 0, src, -1, dst, static_cast<int>(dstSize));
}

RectInt GetPreferredDisplayRect() 
{
    HMONITOR monitor = MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO monitorInfo
    {
        sizeof(MONITORINFO)
    };
    GetMonitorInfo(monitor, &monitorInfo);
    const RECT& r = monitorInfo.rcMonitor;

    return RectInt{.x = r.left,
                   .y = r.top,
                   .width = r.right - r.left,
                   .height = r.bottom - r.top};
}

} // namespace Platform
