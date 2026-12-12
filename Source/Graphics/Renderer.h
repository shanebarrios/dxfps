#pragma once

#include "Core/ShaderStore.h"
#include "Graphics/DebugUI.h"
#include "Graphics/RenderCommon.h"
#include "Graphics/SSSPass.h"
#include "Lib/D3D12MemAlloc.h"
#include "Lib/Utility.h"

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

    void DrawRenderWorld(RenderWorld& world);

    void DrawMainPass(RenderWorld& world, Graphics::GraphicsContext& ctx);

    void DrawShadowPass(RenderWorld& world, Graphics::GraphicsContext& ctx);

    void DrawTransparentPass(RenderWorld& world,
                             Graphics::GraphicsContext& ctx);

    void DrawMeshPass(RenderWorld& world, const MeshPass& pass,
                      Graphics::GraphicsContext& ctx);

    void DrawSkybox(RenderWorld& world, Graphics::GraphicsContext& ctx);

    void DrawColoredCube(Graphics::GraphicsContext& ctx, Float3 color,
                         const Math::Mat4& transform);

    Graphics::Texture& Composite(Graphics::GraphicsContext& ctx,
                                 Graphics::Texture& diffuse,
                                 Graphics::Texture& specular,
                                 Graphics::Texture& albedo,
                                 Graphics::Texture& out);

    Graphics::Texture& Postprocess(Graphics::GraphicsContext& ctx,
                                   Graphics::Texture& image);

    void LoadWorld(const RenderWorld& world);

    MeshSuballocation SuballocateMesh(usize size);

    void FreeMeshSuballocation(MeshSuballocation& alloc);

    Graphics::GPUBuffer& GetMegaMeshBuffer() { return mMegaBuffer; }

    Graphics::ShaderStore& GetShaderStore() { return mShaderStore; }

    void ToggleDebugUI(bool enabled);

  private:
    void InitPipelines();

    void RecreateScreenTextures();

    void SetFrameConstants(Graphics::GraphicsContext& ctx,
                           const RenderWorld& scene);

    void SetCameraConstants(Graphics::GraphicsContext& ctx,
                            const Camera& camera);

    template <SameAs<Graphics::Texture>... Ts>
    Graphics::Texture& GetTmpScreenTex(const Ts&... conflicts)
    {
        for (auto& tex : mTmpScreenTextures)
        {
            if (((&tex != &conflicts) && ...))
            {
                return tex;
            }
        }
        ASSERT(false);
    }

  private:
    Array<Graphics::GPUBuffer, Graphics::FramesInFlight>
        mFrameConstantBuffers{};
    usize mConstantBufferOffset = 0;

    Graphics::ShaderStore mShaderStore{};
    Graphics::GraphicsContext mGraphicsContext{};

    struct GBufferSlot
    {
        enum Type : usize
        {
            Diffuse = 0,
            Specular,
            Albedo,
            Count
        };
    };

    Array<Graphics::Texture, GBufferSlot::Count> mGBuffer{};
    Array<Graphics::Texture, 2> mTmpScreenTextures{};
    Graphics::Texture mLDRTex{};

    Graphics::Texture mDepthBuffer{};

    Graphics::Texture* mColorTex{};

    Graphics::GPUBuffer mMegaBuffer{};
    D3D12MA::VirtualBlock* mMegaBlock = nullptr;

    ID3D12CommandSignature* mIndirectDrawSignature = nullptr;

    HashTable<PipelineKey, PipelineIndex> mPipelineMap{};
    DynArray<Graphics::Pipeline> mObjectPipelines{};
    Graphics::Pipeline mColoredCubePipeline{};
    Graphics::Pipeline mIrradiancePrefilterPipeline{};
    Graphics::Pipeline mSkyboxPipeline{};
    Graphics::Pipeline mToneMapPipeline{};
    Graphics::Pipeline mCompositePipeline{};

    Graphics::GPUBuffer mSHBuffer{};

    SSSPass mSSSPass{};
    DebugUI mDebugUI{};

    bool mDebugUIEnabled = false;
};

} // namespace Graphics
  //
inline Graphics::Renderer gRenderer;

namespace Graphics
{
inline Graphics::ShaderStore& GetShaderStore()
{
    return gRenderer.GetShaderStore();
}
} // namespace Graphics
