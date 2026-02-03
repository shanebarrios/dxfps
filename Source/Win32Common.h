#pragma once

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#ifdef min
#undef min
#endif
#ifdef max
#undef max
#endif

[[noreturn]] void FatalHR(HRESULT hr, const char* expr, const char* file,
                          int line);

#define HR_CHECK(expr)                                                         \
    do                                                                         \
    {                                                                          \
        HRESULT _hr = (expr);                                                  \
        if (FAILED(_hr))                                                       \
        {                                                                      \
            FatalHR(_hr, #expr, __FILE__, __LINE__);                           \
        }                                                                      \
    } while (0)
