#include "Platform/Win32/Win32Common.h"

// TODO
#include "Lib/Format.h"

void HRToStr(HRESULT hr, char* buf, usize bufSize)
{
    FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM, nullptr, hr,
                   MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), buf,
                   static_cast<DWORD>(bufSize), nullptr);
}

[[noreturn]] void FatalHR(HRESULT hr, const char* expr, const char* file,
                          int line)
{

    char msg[256];
    HRToStr(hr, msg, 256);

    char buf[1024];
    FormatTo<"HRESULT FAILURE\n"
             "Expr     : {}\n"
             "HR       : {}\n"
             "Msg      : {}\n"
             "Location : {}:{}\n">(
        buf, sizeof(buf), expr, static_cast<unsigned int>(hr), msg, file, line);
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
    FormatTo<"ASSERTION FAILURE: {}\n{}:{}\n">(buf, sizeof(buf), expr, file,
                                               line);
    MessageBoxA(nullptr, buf, "ASSERTION FAILURE", MB_OK);
#ifdef _DEBUG
    __debugbreak();
#endif
    ExitProcess(1);
}
