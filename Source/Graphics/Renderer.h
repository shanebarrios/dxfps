#pragma once

#include "Graphics/RenderCommon.h"

class RenderWorld;
using PipelineIndex = u16;

namespace Graphics
{
class Renderer
{
  public:
    void Init();
    void Shutdown();
    void OnResize(int width, int height);

    void Render(const RenderWorld& scene);
    void BeginFrame();

    void EndFrame();

    PipelineIndex GetPipeline(PipelineKey key);

    void DrawRenderWorld(const RenderWorld& scene);

  private:
    void InitPipelines();

    void SetFrameConstants(Graphics::GraphicsContext* ctx,
                           const RenderWorld& scene);

  private:
    Array<Graphics::GPUBuffer*, Graphics::FramesInFlight>
        mFrameConstantBuffers{};
    usize mConstantBufferOffset = 0;

    Graphics::GraphicsContext* mGraphicsContext = nullptr;

    Graphics::Texture* mMSAARenderTex = nullptr;
    Graphics::Texture* mDepthBuffer = nullptr;

    HashTable<PipelineKey, PipelineIndex> mPipelineMap{};
    DynArray<Graphics::Pipeline*> mPipelines{};
};
} // namespace Graphics
  //
inline Graphics::Renderer gRenderer;
