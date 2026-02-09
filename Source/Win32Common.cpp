#include "Win32Common.h"

// TODO
#include <cstdio>

[[noreturn]] void FatalHR(HRESULT hr, const char* expr, const char* file,
                          int line)
{
    char* msg = nullptr;

    FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM |
                       FORMAT_MESSAGE_IGNORE_INSERTS,
                   nullptr, hr, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
                   (LPSTR)&msg, 0, nullptr);
    // don't free `msg` because we're about to terminate anyways
    char buf[1024];
    snprintf(buf, sizeof(buf),
             "HRESULT FAILURE\n"
             "Expr     : %s\n"
             "HR       : 0x%08X\n"
             "Msg      : %s\n"
             "Location : %s:%d\n",
             expr, static_cast<unsigned int>(hr), msg, file, line);
    MessageBoxA(nullptr, buf, "HRESULT FAILURE", MB_OK);
    // OutputDebugStringA(buf);
#ifdef _DEBUG
    __debugbreak();
#endif
    ExitProcess(1);
}

[[noreturn]] void FatalExpr(const char* expr, const char* file, int line)
{
    char buf[1024];
    snprintf(buf, sizeof(buf), "ASSERTION FAILURE: %s\n%s:%d\n", expr, file,
             line);
    // ShowCursor(TRUE);
    // ClipCursor(nullptr);
    MessageBoxA(nullptr, buf, "ASSERTION FAILURE", MB_OK);
    // #ifdef _DEBUG
    //     __debugbreak();
    // #endif
    ExitProcess(1);
}
