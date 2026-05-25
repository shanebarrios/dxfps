#pragma once

#include "Graphics/RenderCommon.h"
#include "Lib/D3D12MemAlloc.h"

namespace Graphics
{
class RenderWorld;
using PipelineIndex = u16;
struct MeshSuballocation
{
    D3D12MA::VirtualAllocation alloc;
    usize offset;
    usize size;
};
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

    MeshSuballocation SuballocateMesh(usize size);

    void FreeMeshSuballocation(MeshSuballocation& alloc);

    Graphics::GPUBuffer* GetMegaMeshBuffer() { return mMegaBuffer; }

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

    Graphics::GPUBuffer* mMegaBuffer = nullptr;
    D3D12MA::VirtualBlock* mMegaBlock = nullptr;

    ID3D12CommandSignature* mIndirectDrawSignature = nullptr;

    HashTable<PipelineKey, PipelineIndex> mPipelineMap{};
    DynArray<Graphics::Pipeline*> mPipelines{};
};
} // namespace Graphics
  //
inline Graphics::Renderer gRenderer;
