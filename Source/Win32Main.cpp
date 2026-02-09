#include "RenderSystem.h"
#include "Win32Common.h"
#include "Platform.h"
#include "Memory.h"
#include "Window.h"
#include "Timer.h"
#include "Input.h"
#include "Scene.h"
#include <stdio.h>

struct FrameStats
{
    int totalFrames;
    int framesInSecond;
    float totalTime;
    float lastSecond;
};

FrameStats gFrameStats;
bool gShouldQuit = false;

static void BigInit()
{
    Platform::Init();
    gPermanentAllocator.Init(4_MB, 512_MB);
    gSingleFrameAllocator.Init(4_MB, 512_MB);
    gMainWindow.Init("Stuff", 1920, 1080);
    gMainWindow.SetCursorMode(CursorMode::Hidden);
    gRenderSystem.Init();
}

static void BigShutdown()
{
    gRenderSystem.Shutdown();
    gMainWindow.Shutdown();
    gPermanentAllocator.Free();
    gSingleFrameAllocator.Free();
    Platform::Shutdown();
}

static void HandleEvents()
{
    Event event;
    while ((event = PollEvent()).type != EventType::Empty)
    {
        switch (event.type)
        {
        case EventType::Key: {
            Input::UpdateKeyState(event.key.code, event.key.state);
            if (event.key.code == KeyCode::Esc)
                gShouldQuit = true;
        }
        break;
        case EventType::Quit: {
            gShouldQuit = true;
        }
        break;
        case EventType::MouseMove: {
            Input::UpdateMouseDelta(event.mouseMove.dx, event.mouseMove.dy);
        }
        break;
        case EventType::Resize: {
            gRenderSystem.ResizeDrawWindow(event.resize.x, event.resize.y);
        }
        break;
        default: break;
        }
    }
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
        Platform::PollEvents();
        UpdateFrameStats(deltaTime);
        HandleEvents();

        Scene& scene = gSceneManager.GetActiveScene();
        scene.Update(deltaTime);
        gRenderSystem.Render(scene);
    }
}

static void RealMain()
{
    BigInit();
    MainLoop();
    BigShutdown();
}

int WINAPI wWinMain(HINSTANCE hInstance,
                    [[maybe_unused]] HINSTANCE hPrevInstance,
                    [[maybe_unused]] LPWSTR lpCmdLine,
                    [[maybe_unused]] int nShowCmd)
{
    gWin32.hInstance = hInstance;

    RealMain();

    return 0;
}
