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
static bool32 sIsPaused = false;
static Timer sDeltaTimer{};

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
   // gRenderWorld.InstantiatePrefab("Models/LeePerrySmith/head.pfab",
            //                  Math::Mat4::Scale(0.1f, 0.1f, 0.1f) * Math::Mat4::RotateY(Math::DegsToRads(180.0f)));    
    gRenderWorld.InstantiatePrefab("Models/man_head_model/scene.pfab", Math::Mat4::Scale(-0.01f, 0.01f, 0.01f) * Math::Mat4::Translate(0.0f, -1.6f, 0.0f));
    gRenderWorld.SetRadianceCubemap("Textures/room2/cubemap.dds");

    // TODO: This should return some sort of handle that can be modified later
    gRenderWorld.AddPointLight(
                         {0.5f, 0.475f, 0.44f},
                         {0.6f, 0.5f, -0.6f});

   // auto mat = gAssetManager.LoadOrGet<Material>("Models/LeePerrySmith/skin_0.matl");
    auto skinMat = gAssetManager.LoadOrGet<Material>(
        "Models/man_head_model/Std_Skin_Head_1.matl");
    skinMat->SetIOR(1.4f);
    skinMat->SetSSSStrength(0.0f);

    auto eyeMat = gAssetManager.LoadOrGet<Material>(
        "Models/man_head_model/Std_Tongue_0.matl");
    eyeMat->SetMetalFactor(0.0f);

    gAssetManager.Release(skinMat);
    gAssetManager.Release(skinMat);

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
    gMainWindow.Init("Demo", 0, 0, DisplayMode::BorderlessFullscreen);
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
    float secondAccumulate = 0.0f;

    while (!sShouldQuit)
    {
        sDeltaTimer.Tick();
        const float deltaTime = sDeltaTimer.GetDeltaTime();
        secondAccumulate += deltaTime;

        ResetFrameStats();

        frameStats.frameTime = deltaTime * 1000.0f;

        Input::Frame();

        gEventSystem.HandleEvents();

        gRenderWorld.Update(sDeltaTimer);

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

void Unpause() 
{
    sIsPaused = false;
    gRenderer.ToggleDebugUI(false);
    gMainWindow.SetCursorMode(CursorMode::Hidden);
    sDeltaTimer.Resume();
}

void Pause() 
{
    sIsPaused = true;
    gRenderer.ToggleDebugUI(true);
    gMainWindow.SetCursorMode(CursorMode::Visible);
    sDeltaTimer.Pause();
    Input::Reset();
}

bool32 IsPaused()
{
    return sIsPaused;
}


} // namespace Engine
