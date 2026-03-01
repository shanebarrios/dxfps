
#include "DX12Renderer.h"
#include "Events.h"
#include "File.h"
#include "Input.h"
#include "Memory.h"
#include "Platform.h"
#include "Scene.h"
#include "Span.h"
#include "Timer.h"
#include "Window.h"
#include <stdio.h>

struct FrameStats
{
    int totalFrames;
    int framesInSecond;
    float totalTime;
    float lastSecond;
};
FrameStats gFrameStats;
bool32 gShouldQuit = false;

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
    gRenderSystem.Init();
    gSceneManager.Init();
}

static void BigShutdown()
{
    gSceneManager.Shutdown();
    gRenderSystem.Shutdown();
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

        Scene& scene = gSceneManager.GetActiveScene();
        scene.Update(timer);
        gRenderSystem.Render(scene, timer);
        gSingleFrameAllocator.Reset();
    }
}

int RealMain()
{
    BigInit();
    MainLoop();
    BigShutdown();
    DynArray<int> arr{};
    arr.Append(5);
    arr.Append(3);
    Span<int> foo{arr};

    return 0;
}
