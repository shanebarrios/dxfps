#pragma once

#include "RenderCommon.h"
#include "Span.h"
#include "TempBuffer.h"

class Window;
class Scene;

struct Renderable;
struct ID3D12RootSignature;
class Camera;
class Timer;

namespace Graphics
{
struct Pipeline;
struct Context;
struct GPUResource;
struct Texture;
struct GPUBuffer;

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
    LinearConstantBuffer mStaticConstantBuffer;

    Context* mGraphicsContext;
    Pipeline* mOpaquePipeline;
    Pipeline* mTransparentPipeline;
    Texture* mDepthBuffer;
    GPUBuffer* mIndexBuffer;
    GPUBuffer* mVertexBuffer;
};
} // namespace Graphics

inline Graphics::Renderer gRenderSystem;
