
#include "Core/Events.h"
#include "Core/Input.h"
#include "Core/Memory.h"
#include "Core/TestApp.h"
#include "Core/Window.h"
#include "Lib/File.h"
#include "Lib/Timer.h"
#include "Platform/Platform.h"
#include <cstdio>

struct FrameStats
{
    int totalFrames;
    int framesInSecond;
    float totalTime;
    float lastSecond;
};
FrameStats gFrameStats;
bool32 gShouldQuit = false;

static TestApp app;

static void BigInit()
{
    Platform::Init();
    // This would likely have to change in the future
    gPermanentAllocator.Init(4_MB, 512_MB);
    gSingleFrameAllocator.Init(4_MB, 512_MB);
    gScratchAllocator.Init(4_MB, 512_MB);
    gFileSystem.Init();
    gMainWindow.Init("Stuff", 1920, 1080);
    gMainWindow.SetCursorMode(CursorMode::Hidden);
    gEventSystem.Init();
    app.Init();
}

static void BigShutdown()
{
    app.Shutdown();
    gEventSystem.Shutdown();
    gFileSystem.Shutdown();
    gMainWindow.Shutdown();
    gScratchAllocator.Free();
    gSingleFrameAllocator.Free();
    gPermanentAllocator.Free();
    Platform::Shutdown();
}

static void UpdateFrameStats(float delta)
{
    gFrameStats.totalFrames++;
    gFrameStats.framesInSecond++;
    gFrameStats.totalTime += delta;
    if (gFrameStats.totalTime - gFrameStats.lastSecond >= 1.0f)
    {
        const float fps = static_cast<float>(gFrameStats.framesInSecond);
        const float frameTime = 1000.0f / fps;
        char buf[1024];
        snprintf(buf, 1024, "%s  FPS: %.2f  Frame Time: %.2f ms", "Engine", fps,
                 frameTime);
        gMainWindow.SetCaption(buf);
        gFrameStats.framesInSecond = 0;
        gFrameStats.lastSecond += 1.0f;
    }
}

static void MainLoop()
{
    Timer timer;
    while (!gShouldQuit)
    {
        timer.Tick();
        const float deltaTime = timer.GetDeltaTime();
        Input::Frame();
        UpdateFrameStats(deltaTime);

        gEventSystem.HandleEvents();
        app.Update(timer);
        app.Render();

        gSingleFrameAllocator.Reset();
    }
}

int RealMain()
{
    BigInit();
    MainLoop();
    BigShutdown();

    return 0;
}
