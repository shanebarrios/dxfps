#pragma once

// Right now, this just forwards calls to the back end renderer
// In the future, this would do more high level processing
#include "DX12Renderer.h"

class Window;
class Scene;

class RenderSystem
{
  public:
    RenderSystem() = default;

    void Init();

    void Shutdown();

    void Render(const Scene& scene);

    void ResizeDrawWindow(int width, int height);

  private:
    DX12Renderer mBackend;
};

inline RenderSystem gRenderSystem;
