#include "Timer.h"
#include "Win32Common.h"

struct PlatformTimer
{
    uint64_t startCounter;
    uint64_t curCounter;
    uint64_t prevCounter;
    uint64_t totalCounter;
    float counterPeriod;
    float deltaTime;
    bool paused;
};

Timer::Timer()
{
    m_impl = std::make_unique<PlatformTimer>();
    LARGE_INTEGER frequency;
    QueryPerformanceFrequency(&frequency);
    m_impl->counterPeriod = 1.0f / frequency.QuadPart;
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    m_impl->startCounter = m_impl->curCounter = m_impl->prevCounter =
        counter.QuadPart;
}

Timer::~Timer() {}

void Timer::Tick()
{
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    m_impl->prevCounter = m_impl->curCounter;
    m_impl->curCounter = counter.QuadPart;
    if (m_impl->paused)
    {
        m_impl->deltaTime = 0.0f;
        return;
    }
    if (m_impl->curCounter >= m_impl->prevCounter)
    {
        const uint64_t diff = m_impl->curCounter - m_impl->prevCounter;
        m_impl->totalCounter += diff;
        m_impl->deltaTime = diff * m_impl->counterPeriod;
    }
    else
    {
        m_impl->deltaTime = 0.0f;
    }
}

float Timer::GetDeltaTime() const
{
    return m_impl->deltaTime;
}

float Timer::GetTotalTime() const
{
    return m_impl->totalCounter * m_impl->counterPeriod;
}

void Timer::Pause()
{
    m_impl->paused = true;
}

void Timer::Resume()
{
    m_impl->paused = false;
}

void Timer::Reset()
{
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    m_impl->startCounter = m_impl->curCounter = m_impl->prevCounter =
        counter.QuadPart;
    m_impl->deltaTime = 0.0f;
    m_impl->paused = false;
}
