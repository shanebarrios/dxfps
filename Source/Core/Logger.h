#pragma once

#include "Core/File.h"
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

    template <LogLevel Level, typename... Args>
    void Log(const char* fmt, Args&&... args);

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

template <LogLevel level, typename... Args>
void Logger::Log(const char* fmt, Args&&... args)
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
        std::snprintf(msg + writePos, sizeof(msg) - writePos, fmt, args...);

    if (writePos < sizeof(msg) - 1)
    {
        msg[writePos++] = '\n';
        msg[writePos++] = '\0';
    }
    else
    {
        Platform::Printf("Log message truncated\n");
        msg[sizeof(msg) - 2] = '\n';
        msg[sizeof(msg) - 1] = '\0';
    }

    Platform::Printf(msg);
}

inline Logger gLogger;

#define LOG_VERBOSE(...) gLogger.Log<LogLevel::Verbose>(__VA_ARGS__)
#define LOG_INFO(...) gLogger.Log<LogLevel::Info>(__VA_ARGS__)
#define LOG_WARN(...) gLogger.Log<LogLevel::Warn>(__VA_ARGS__)
#define LOG_ERROR(...) gLogger.Log<LogLevel::Error>(__VA_ARGS__)
