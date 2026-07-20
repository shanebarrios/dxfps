#pragma once

#include "Core/File.h"
#include "Lib/Format.h"
#include "Platform/Platform.h"
#include <cstdio>

enum class LogLevel
{
    Verbose,
    Info,
    Warn,
    Error
};

class Logger
{
  public:
    void SetLogLevel(LogLevel level) { mLogLevel = level; }

    void Init();

    void Shutdown();

    template <FixedString Fmt, LogLevel Level, typename... Args>
    void Log(Args&&... args);

    template <FixedString Fmt, typename... Args> void Print(Args&&... args);

    template <FixedString Fmt, typename... Args> void PrintLn(Args&&... args);

  private:
    LogLevel mLogLevel;
};

namespace detail
{
constexpr StringView LogLevelToStr(LogLevel level)
{
    switch (level)
    {
    case LogLevel::Verbose: return "[verbose]";
    case LogLevel::Info: return "[info]";
    case LogLevel::Warn: return "[warn]";
    case LogLevel::Error: return "[error]";
    default: return "";
    }
}
} // namespace detail

template <FixedString Fmt, LogLevel level, typename... Args>
inline void Logger::Log(Args&&... args)
{
    if (level < mLogLevel)
        return;

    constexpr StringView frontFmt = "[%04d-%02d-%02d %02d:%02d:%02d.%04d] %s: ";

    usize writePos = 0;
    char msg[512];

    const Platform::Time time = Platform::GetTime();
    writePos +=
        std::snprintf(msg, sizeof(msg), frontFmt.Data(), time.year, time.month,
                      time.day, time.hour, time.minute, time.second,
                      time.milliseconds, detail::LogLevelToStr(level).Data());
    writePos +=
        FormatTo<Fmt>(msg + writePos, 512 - writePos, Forward<Args>(args)...);

    if (writePos < sizeof(msg) - 1)
    {
        msg[writePos++] = '\n';
        msg[writePos++] = '\0';
    }
    else
    {
        Platform::Print("Log message truncated\n");
        msg[sizeof(msg) - 2] = '\n';
        msg[sizeof(msg) - 1] = '\0';
    }

    Platform::Print(msg);
}

template <FixedString Fmt, typename... Args>
inline void Logger::Print(Args&&... args)
{
    char msg[512];
    FormatTo<Fmt>(msg, 512, Forward<Args>(args)...);
    Platform::Print(msg);
}

template <FixedString Fmt, typename... Args>
inline void Logger::PrintLn(Args&&... args)
{
    char msg[512];
    usize writePos = FormatTo<Fmt>(msg, 512, Forward<Args>(args)...);
    if (writePos < sizeof(msg) - 1)
    {
        msg[writePos++] = '\n';
        msg[writePos++] = '\0';
    }
    else
    {
        msg[sizeof(msg) - 2] = '\n';
        msg[sizeof(msg) - 1] = '\0';
    }
    Platform::Print(msg);
}

inline Logger gLogger;

#define LOG_VERBOSE(fmt, ...) gLogger.Log<fmt, LogLevel::Verbose>(__VA_ARGS__)
#define LOG_INFO(fmt, ...) gLogger.Log<fmt, LogLevel::Info>(__VA_ARGS__)
#define LOG_WARN(fmt, ...) gLogger.Log<fmt, LogLevel::Warn>(__VA_ARGS__)
#define LOG_ERROR(fmt, ...) gLogger.Log<fmt, LogLevel::Error>(__VA_ARGS__)
#define PRINT(fmt, ...) gLogger.Print<fmt>(__VA_ARGS__)
#define PRINT_LN(fmt, ...) gLogger.PrintLn<fmt>(__VA_ARGS__)
