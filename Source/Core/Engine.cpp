#include "Core/Engine.h"
#include "Assets/AssetLib.h"
#include "Core/AssetManager.h"
#include "Core/Events.h"
#include "Core/Logger.h"
#include "Core/Window.h"
#include "Graphics/GraphicsDevice.h"
#include "Graphics/RenderWorld.h"
#include "Graphics/Renderer.h"
#include "Lib/Timer.h"
#include "Lib/Types.h"

namespace Engine
{
static bool32 sShouldQuit = false;

static void DisplayFrameStats()
{
    char buf[1024];
    const int fps = static_cast<int>(1000 / frameStats.frameTime);
    FormatTo<"Frame time: {} ms, FPS: {}, draw count: {}, triangle count: {}">(
        buf, sizeof(buf), frameStats.frameTime, fps, frameStats.drawCallCount,
        frameStats.triangleCount);
    gMainWindow.SetCaption(buf);
}

static void ResetFrameStats()
{
    frameStats.drawCallCount = frameStats.triangleCount = 0;
}

static void PopulateScene()
{
    gRenderWorld.InstantiatePrefab("Models/LeePerrySmith/head.pfab",
                              Math::Mat4::Scale(1.0f, 1.0f, 1.0f));    
    gRenderWorld.SetRadianceCubemap("Textures/room2/cubemap.dds");

    auto mat = gAssetManager.LoadOrGet<Material>("Models/LeePerrySmith/skin_0.matl");
    mat->SetIOR(1.4f);
    mat->SetSSSStrength(10.0f);
    gRenderer.LoadWorld(gRenderWorld);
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
    gRenderer.Init();
    gAssetManager.Init();
    gRenderWorld.Init();
    PopulateScene();
    gRenderWorld.Build();
    gGraphicsDevice.WaitIdle();

    LOG_INFO("Engine initialized");
}

void Shutdown()
{
    LOG_INFO("Engine shutting down");
    gGraphicsDevice.WaitIdle();
    gRenderWorld.Shutdown();
    gAssetManager.Shutdown();
    gRenderer.Shutdown();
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
        gRenderWorld.Update(deltaTimer);

        gRenderer.BeginFrame();
        gRenderWorld.Build();
        gRenderer.DrawRenderWorld(gRenderWorld);
        gRenderer.EndFrame();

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
    gRenderer.OnResize(width, height);
}

} // namespace Engine
