#include "Platform.h"
#include "Timer.h"
#include "Common.h"

Timer::Timer()
{
    Reset();
}

void Timer::Tick()
{
    mPrevCounter = mCurCounter;
    mCurCounter = Platform::ReadHighResTimer();
    if (mPaused)
    {
        mDeltaTime = 0.0f;
        return;
    }
    if (mCurCounter >= mPrevCounter)
    {
        const uint64_t diff = mCurCounter - mPrevCounter;
        mTotalCounter += diff;
        mDeltaTime = diff * Platform::g_info.highResTimerPeriod;
    }
    else
    {
        mDeltaTime = 0.0f;
    }
}

float Timer::GetTotalTime() const
{
    return mTotalCounter * Platform::g_info.highResTimerPeriod;
}

void Timer::Reset()
{
    mStartCounter = mCurCounter = mPrevCounter = Platform::ReadHighResTimer();
    mTotalCounter = 0;
    mDeltaTime = 0.0f;
    mPaused = false;
}
