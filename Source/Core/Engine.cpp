#include "Core/Engine.h"
#include "Core/Events.h"
#include "Core/Logger.h"
#include "Core/TestApp.h"
#include "Core/Window.h"
#include "Lib/Timer.h"
#include "Lib/Types.h"
#include <iterator>

namespace Engine
{
static bool32 sShouldQuit = false;
static TestApp sApp;

static void DisplayFrameStats()
{
    char buf[1024];
    const int fps = static_cast<int>(1000 / frameStats.frameTime);
    snprintf(buf, 1024,
             "Frame time: %.2f ms, FPS: %d, draw count: %d, triangle count: %d",
             frameStats.frameTime, fps, frameStats.drawCallCount,
             frameStats.triangleCount);
    gMainWindow.SetCaption(buf);
}

static void ResetFrameStats()
{
    frameStats.drawCallCount = frameStats.triangleCount = 0;
}

void Init()
{
    LOG_INFO("Engine beginning initialization");
    Platform::Init();
    // This would likely have to change in the future
    gMemorySystem.Init();
    gFileSystem.Init();
    gLogger.Init();
    gMainWindow.Init("Stuff", 1920, 1080);
    gMainWindow.SetCursorMode(CursorMode::Hidden);
    gEventSystem.Init();
    sApp.Init();

    LOG_INFO("Engine initialized");
}

void Shutdown()
{
    LOG_INFO("Engine shutting down");
    sApp.Shutdown();
    gEventSystem.Shutdown();
    gFileSystem.Shutdown();
    gLogger.Shutdown();
    gMainWindow.Shutdown();
    gMemorySystem.Shutdown();
    Platform::Shutdown();
}

void MainLoop()
{
    Timer deltaTimer{};
    float secondAccumulate = 0.0f;

    while (!sShouldQuit)
    {
        deltaTimer.Tick();
        const float deltaTime = deltaTimer.GetDeltaTime();
        secondAccumulate += deltaTime;

        ResetFrameStats();

        frameStats.frameTime = deltaTime * 1000.0f;

        Input::Frame();

        gEventSystem.HandleEvents();
        sApp.Update(deltaTimer);
        sApp.Render();

        gMemorySystem.EndFrame();

        if (secondAccumulate >= 1.0f)
        {
            secondAccumulate -= 1.0f;
            DisplayFrameStats();
        }
    }
}

void Quit()
{
    sShouldQuit = true;
}

void Resize(int width, int height)
{
    sApp.OnResize(width, height);
}

} // namespace Engine
