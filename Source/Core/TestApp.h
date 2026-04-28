#pragma once

#include "Graphics/Camera.h"
#include "Graphics/Graphics.h"
#include "Graphics/RenderCommon.h"
#include "Lib/DynArray.h"
#include "Lib/HashTable.h"
#include "Lib/String.h"

namespace Obj
{
struct Model;
}

class Timer;

class TestApp
{
  public:
    void Init();

    void Shutdown();

    void Update(const Timer& gameTimer);

    void Render();

  private:
    void InitPipelines();

    void InitScene();

    void UploadMaterialsGPU(Span<const MaterialConstants> materials);

    Mesh* CreateMesh(Span<const Vertex> vertices, Span<const u16> indices,
                     DynArray<Submesh>&& submeshes);

    void SetFrameConstants(bool mirrored = false);

    void Draw(Span<const Renderable> objects);

  private:
    Array<Graphics::GPUBuffer*, Graphics::FramesInFlight>
        mFrameConstantBuffers{};
    usize mConstantBufferOffset = 0;

    Graphics::GraphicsContext* mGraphicsContext = nullptr;
    Graphics::Pipeline* mOpaquePipeline = nullptr;
    Graphics::Texture* mDepthBuffer = nullptr;
    Graphics::GPUBuffer* mMaterialBuffer = nullptr;
    usize mNumMaterials = 0;

    Camera mCamera{};
    Math::Float4 mAmbientLight{0.2f, 0.2f, 0.2f, 1.0f};
    DynArray<Renderable> mObjects{};
    StaticArr<Light, MAX_LIGHTS> mLights{};

    HashTable<StringID, Mesh*> mMeshes{};
    HashTable<StringID, Graphics::Texture*> mTextures{};
};
