#pragma once

#include <cstdint>
#include <memory>

struct PlatformTimer;

class Timer
{
  public:
    Timer();
    ~Timer();

    void Tick();

    float GetDeltaTime() const;

    float GetTotalTime() const;

    void Pause();

    void Resume();

    void Reset();

  private:
    std::unique_ptr<PlatformTimer> m_impl{};
};
