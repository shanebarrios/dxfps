#pragma once

#include "Core/Types.h"

#ifndef ENABLE_ASSERTS
#ifdef _DEBUG
#define ENABLE_ASSERTS 1
#endif
#endif

#if ENABLE_ASSERTS
#define ASSERT(expr)                                                           \
    do                                                                         \
    {                                                                          \
        if (!(expr))                                                           \
        {                                                                      \
            FatalExpr(#expr, __FILE__, __LINE__);                              \
        }                                                                      \
    } while (0)
#else
#define ASSERT(expr)
#endif

[[noreturn]] void FatalExpr(const char* expr, const char* file, int line);
