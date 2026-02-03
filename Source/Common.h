#pragma once

#ifdef _MSC_VER
#include <intrin.h>
#define DEBUG_BREAK() __debugbreak()
#else
#define DEBUG_BREAK() raise(SIGTRAP)
#endif

#ifndef ENABLE_ASSERTS
#ifdef _DEBUG
#define ENABLE_ASSERTS 1
#endif
#endif

#if ENABLE_ASSERTS
#define ASSERT(expr) do
{
    if (!(expr))
    {
    }
}
#endif
