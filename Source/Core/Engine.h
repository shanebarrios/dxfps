#pragma once

#include "Lib/Types.h"

namespace Engine
{
struct FrameStats
{
    int triangleCount;
    int drawCallCount;
    float frameTime;
};
inline FrameStats frameStats;

void Init();

void Shutdown();

void MainLoop();

void Quit();

void Resize(int width, int height);

void Unpause();

void Pause();

bool32 IsPaused();
} // namespace Engine
