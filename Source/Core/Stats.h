#pragma once

namespace Engine
{
struct Stats
{
    int totalFrames;
    int framesInSecond;
    float totalTime;
    float lastSecond;
};

inline Stats stats;

void Init();

void Shutdown();

void MainLoop();

} // namespace Engine
  //
  //
