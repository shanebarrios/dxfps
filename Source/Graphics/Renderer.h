#pragma once

struct Scene;
#include "RenderCommon.h"

namespace Graphics
{
class Renderer
{
  public:
    void Init();
    void Shutdown();
    void OnResize(int width, int height);

    void BeginFrame();

    void BuildDrawQueue(const Scene& scene);
    void UpdateFrameData(const Scene& scene);

  private:
    Array<Graphics::GPUBuffer*, Graphics::FramesInFlight>
        mFrameConstantBuffers{};
    usize mConstantBufferOffset = 0;
};
} // namespace Graphics
