#include "RenderSystem.h"

void RenderSystem::Init()
{
    mBackend.Init();
}

void RenderSystem::Shutdown()
{
    mBackend.Shutdown();
}

void RenderSystem::Render(const Scene& scene)
{
    mBackend.Render(scene);
}

void RenderSystem::ResizeDrawWindow(int width, int height)
{
    mBackend.ResizeDrawWindow(width, height);
}
