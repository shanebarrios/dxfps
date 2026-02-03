#pragma once

#include "Window.h"
#include "DX12Renderer.h"
#include "Timer.h"
#include <string_view>
#include <string>

class App
{
  public:
    static App* Instance();

    explicit App(std::string_view name = "App");
    ~App();

    void Run();

  private:
    void UpdateFrameStats();

    void OnActivate(bool active);

  private:
    Window m_window;
    Timer m_timer;
    DX12Renderer m_renderer;
    std::string m_name;
};
