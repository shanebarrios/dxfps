#pragma once
#include "Graphics/Graphics.h"

namespace Graphics
{
class DebugUI
{
  public:
    void Init();

    void BeginFrame(GraphicsContext& ctx);

    void EndFrame(GraphicsContext& ctx);

    void Shutdown();

  private:
};
} // namespace Graphics