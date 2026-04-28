#pragma once

#include "Core/Common.h"

struct PlatformTimer;

class Timer
{
  public:
    Timer();

    void Tick();

    float GetDeltaTime() const { return mDeltaTime; }

    float GetTotalTime() const;

    void Pause() { mPaused = true; }

    void Resume() { mPaused = false; }

    void Reset();

  private:
    u64 mStartCounter;
    u64 mCurCounter;
    u64 mPrevCounter;
    u64 mTotalCounter;
    float mDeltaTime;
    bool32 mPaused;
};
