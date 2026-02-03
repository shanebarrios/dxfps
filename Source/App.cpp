#include "App.h"
#include "Platform.h"
#include <cassert>
#include <format>

static App* s_app;

App::App(std::string_view name)
    : m_window{name, 1280, 720}, m_renderer{m_window}, m_timer{}, m_name{name}
{
    assert(!s_app);
    s_app = this;
    m_window.SetActivateCallback([this](bool active) { OnActivate(active); });
}

App::~App()
{
    s_app = nullptr;
}

void App::Run()
{
    while (!m_window.ShouldClose())
    {
        m_timer.Tick();
        UpdateFrameStats();

        Platform::PollEvents();

        m_renderer.Render();
    }
}

void App::UpdateFrameStats()
{
    static int frames = 0;
    static float elapsed = 0.0f;
    frames++;
    if (m_timer.GetTotalTime() - elapsed >= 1.0f)
    {
        const float fps = static_cast<float>(frames);
        const float frameTime = 1000.0f / fps;
        m_window.SetCaption(std::format(
            "{}  FPS: {:.2f}  Frame time: {:.2f} ms", m_name, fps, frameTime));
        frames = 0;
        elapsed += 1.0f;
    }
}

void App::OnActivate(bool active)
{
    if (active)
        m_timer.Resume();
    else
        m_timer.Pause();
}
