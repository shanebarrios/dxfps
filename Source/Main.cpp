
#include "Core/Events.h"
#include "Core/File.h"
#include "Core/Input.h"
#include "Core/Logger.h"
#include "Core/Memory.h"
#include "Core/TestApp.h"
#include "Core/Window.h"
#include "Lib/Timer.h"
#include "Platform/Platform.h"
#include "Tools/Json.h"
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
    LOG_INFO("Engine beginning initialization");
    Platform::Init();
    // This would likely have to change in the future
    gPermanentAllocator.Init(4_MB, 512_MB);
    gSingleFrameAllocator.Init(4_MB, 512_MB);
    gScratchAllocator.Init(4_MB, 512_MB);
    gFileSystem.Init();
    gLogger.Init();
    gMainWindow.Init("Stuff", 1920, 1080);
    gMainWindow.SetCursorMode(CursorMode::Hidden);
    gEventSystem.Init();
    app.Init();

    LOG_INFO("Engine initialized");
}

static void BigShutdown()
{
    LOG_INFO("Engine shutting down");
    app.Shutdown();
    gEventSystem.Shutdown();
    gFileSystem.Shutdown();
    gLogger.Shutdown();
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
    Optional<Json> json = Json::ParseStr("{ \"hello\": 3.23 }");
    LOG_INFO("%f", *((*json->AsObject())["hello"].AsNumber()));

    MainLoop();
    BigShutdown();
    return 0;
}
