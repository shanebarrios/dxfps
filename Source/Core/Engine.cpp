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
    auto pos = gRenderWorld.GetCamera().GetPos();
    const int fps = static_cast<int>(1000 / frameStats.frameTime);
    FormatTo<"Frame time: {} ms, FPS: {}, draw count: {}, triangle count: {}, pos: ({}, {}, {})">(
        buf, sizeof(buf), frameStats.frameTime, fps, frameStats.drawCallCount, 
        frameStats.triangleCount, pos.GetX(), pos.GetY(), pos.GetZ());
    gMainWindow.SetCaption(buf);
}

static void ResetFrameStats()
{
    frameStats.drawCallCount = frameStats.triangleCount = 0;
}

static void PopulateScene()
{
    CameraSpec camSpec{};
    camSpec.aspect = static_cast<float>(gMainWindow.GetClientWidth()) /
                     static_cast<float>(gMainWindow.GetClientHeight());
    gRenderWorld.InitCamera(camSpec);
    // gRenderWorld.InstantiatePrefab("Models/LeePerrySmith/head.pfab",
    //                  Math::Mat4::Scale(0.1f, 0.1f, 0.1f) *
    //                  Math::Mat4::RotateY(Math::DegsToRads(180.0f)));

    // TODO: This should return some sort of handle that can be modified later
    gRenderWorld.InstantiatePrefab(
        "Models/man_head_model/scene.pfab",
        Math::Mat4::Scale(-0.01f, 0.01f, 0.01f) *
            Math::Mat4::RotateY(Math::DegsToRads(180.0f)) *
            Math::Mat4::Translate(0.0f, -1.6f, 0.0f));
    gRenderWorld.SetRadianceCubemap("Textures/studio2/cubemap.dds", -1.0f);

    const Math::Point3 center{0.0f, 0.0f, 0.1f};
    const Math::Dir3 forward{0.0f, 0.0f, 1.0f};
    const Math::Dir3 right{1.0f, 0.0f, 0.0f};
    const Math::Dir3 up{0.0f, 1.0f, 0.0f};

    // Just some math to get some pretty looking lights
    auto calcPos = [&](float dist, float elevation,
                       float azimuth) -> Math::Point3 {
        const float a = dist * Math::Cos(elevation) * Math::Cos(azimuth);
        const float b = dist * Math::Cos(elevation) * Math::Sin(azimuth);
        const float c = dist * Math::Sin(elevation);
        return center + a * forward + b * right + c * up;
    };

    const Math::Point3 keyPos =
        calcPos(1.5f, Math::DegsToRads(28.0f), Math::DegsToRads(35.0f));
    const Math::Point3 fillPos =
        calcPos(1.2f, Math::DegsToRads(30.0f), Math::DegsToRads(-145.0f));

    // TODO: These should also return a handle (ECS potentially?)
    gRenderWorld.AddSpotLight({1.35f, 1.27f, 1.15f}, keyPos,
                              Math::Normalized(center - keyPos),
                              Math::DegsToRads(11.0f), Math::DegsToRads(18.0f));
    gRenderWorld.AddSpotLight({0.5f, 0.55f, 0.57f}, fillPos,
                              Math::Normalized(center - fillPos),
                              Math::DegsToRads(11.0f), Math::DegsToRads(18.0f));
    auto skinMat = gAssetManager.LoadOrGet<Material>(
        "Models/man_head_model/Std_Skin_Head_1.matl");
    skinMat->SetIOR(1.4f);
    skinMat->SetSSSStrength(1.0f);

    auto eyeMat = gAssetManager.LoadOrGet<Material>(
        "Models/man_head_model/Std_Tongue_0.matl");
    eyeMat->SetMetalFactor(0.0f);

    gAssetManager.Release(skinMat);
    gAssetManager.Release(eyeMat);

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
    gMainWindow.Init("Demo", 0, 0, DisplayMode::Windowed);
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
