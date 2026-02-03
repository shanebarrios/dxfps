#include "Win32Common.h"

#include <stdlib.h>
#include <Strsafe.h>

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
    StringCbPrintfA(buf, sizeof(buf),
                    "HRESULT Failure\n"
                    "Expr     : %s\n"
                    "HR       : 0x%08X\n"
                    "Msg      : %s\n"
                    "Location : %s:%d\n",
                    expr, static_cast<unsigned int>(hr), msg, file, line);
    OutputDebugStringA(buf);
#ifdef _DEBUG
    __debugbreak();
#endif
    abort();
}
