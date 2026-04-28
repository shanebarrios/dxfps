#pragma once

#include <cstdint>

using u8 = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;
using u64 = uint64_t;

using i8 = int8_t;
using i16 = int16_t;
using i32 = int32_t;
using i64 = int64_t;

using usize = size_t;
using isize = ptrdiff_t;

using bool8 = i8;
using bool32 = i32;
using bool64 = i64;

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
