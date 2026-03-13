#pragma once

#include "GraphicsDevice.h"
#include "RenderCommon.h"
#include "Span.h"

class Window;
class Scene;

struct Renderable;
class Camera;
class Timer;

namespace Graphics
{

class Renderer
{
  public:
    static Renderer& Get()
    {
        extern Renderer gRenderSystem;
        return gRenderSystem;
    }

    void Init();

    void Shutdown();

    void Render(const Scene& scene, const Timer& gameTimer);

    MaterialHandle AllocStaticMaterial(const Material& material);

  private:
    void InitPipelines();

    void BeginFrame(const Scene& scene, const Timer& gameTimer);

    void Draw(Span<const Renderable> objects);

    void EndFrame();

  private:
    PipelineState mOpaquePipelineState;
    PipelineState mTransparentPipelineState;
};
} // namespace Graphics

inline Graphics::Renderer gRenderSystem;
