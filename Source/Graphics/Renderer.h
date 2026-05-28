#pragma once

#include "Graphics/RenderCommon.h"
#include "Lib/D3D12MemAlloc.h"

class Camera;
namespace Graphics
{
class RenderWorld;
struct MeshPass;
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

    void BeginFrame();

    void EndFrame();

    PipelineIndex GetPipeline(PipelineKey key);

    void DrawRenderWorld(const RenderWorld& world);

    void DrawMainPass(const RenderWorld& world, Graphics::GraphicsContext* ctx);

    void DrawShadowPass(const RenderWorld& world,
                        Graphics::GraphicsContext* ctx);

    void DrawMeshPass(const RenderWorld& world, const MeshPass& pass,
                      Graphics::GraphicsContext* ctx);

    MeshSuballocation SuballocateMesh(usize size);

    void FreeMeshSuballocation(MeshSuballocation& alloc);

    Graphics::GPUBuffer* GetMegaMeshBuffer() { return mMegaBuffer; }

  private:
    void InitPipelines();

    void SetFrameConstants(Graphics::GraphicsContext* ctx,
                           const RenderWorld& scene);

    void SetCameraConstants(Graphics::GraphicsContext* ctx,
                            const Camera& camera);

  private:
    Array<Graphics::GPUBuffer*, Graphics::FramesInFlight>
        mFrameConstantBuffers{};
    usize mConstantBufferOffset = 0;

    Graphics::GraphicsContext* mGraphicsContext = nullptr;

    Graphics::Texture* mMSAARenderTex = nullptr;
    Graphics::Texture* mShadowMap = nullptr;
    Array<Descriptor, 6> mShadowMapDSVS{};

    Graphics::Texture* mDepthBuffer = nullptr;

    Graphics::GPUBuffer* mMegaBuffer = nullptr;
    D3D12MA::VirtualBlock* mMegaBlock = nullptr;

    ID3D12CommandSignature* mIndirectDrawSignature = nullptr;

    HashTable<PipelineKey, PipelineIndex> mPipelineMap{};
    DynArray<Graphics::Pipeline*> mObjectPipelines{};
    Graphics::Pipeline* mColoredCubePipeline{};
};
} // namespace Graphics
  //
inline Graphics::Renderer gRenderer;
