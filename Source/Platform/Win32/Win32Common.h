#pragma once

#include "Lib/Types.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>
#include <combaseapi.h>
// Somehow these still get defined in some places
// WTF Windows. What were we thinking
#ifdef min
#undef min
#endif
#ifdef max
#undef max
#endif
#ifdef near
#undef near
#endif
#ifdef far
#undef far
#endif

struct Win32State
{
    HINSTANCE hInstance;
    HWND mainHwnd;
    HANDLE hConsole;
};

inline Win32State gWin32;

void HRToStr(HRESULT hr, char* buf, usize bufSize);

[[noreturn]] void FatalHR(HRESULT hr, const char* expr, const char* file,
                          int line);

template <typename T> inline void SafeRelease(T*& ptr)
{
    if (ptr)
        ptr->Release();
    ptr = nullptr;
}

#define HR_CHECK(expr)                                                         \
    do                                                                         \
    {                                                                          \
        HRESULT _hr = (expr);                                                  \
        if (FAILED(_hr))                                                       \
        {                                                                      \
            FatalHR(_hr, #expr, __FILE__, __LINE__);                           \
        }                                                                      \
    } while (0)
