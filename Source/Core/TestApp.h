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

    void Submit(Mesh* mesh,
                const Math::Mat4& transform = Math::Mat4::Identity(),
                bool shadow = false);

    void DrawRenderables(Span<const Renderable> renderables);

    Mesh* CreateMesh(const Obj::Model& model);
    MeshBuffers UploadMeshData(Span<const Vertex> vertices,
                               Span<const u16> indices);

    void SetFrameConstants(bool mirrored = false);

    void Draw();

    void UploadMaterials();

    Material& CreateMaterial(StringID name);

  private:
    Array<Graphics::GPUBuffer*, Graphics::FramesInFlight>
        mFrameConstantBuffers{};
    usize mConstantBufferOffset = 0;

    Graphics::GraphicsContext* mGraphicsContext = nullptr;

    Graphics::Pipeline* mOpaquePipeline = nullptr;
    Graphics::Pipeline* mMarkStencilPipeline = nullptr;
    Graphics::Pipeline* mTransparentPipeline = nullptr;
    Graphics::Pipeline* mDrawReflectionsPipeline = nullptr;
    Graphics::Pipeline* mShadowPipeline = nullptr;

    Graphics::Texture* mDepthBuffer = nullptr;

    Graphics::GPUBuffer* mMaterialBuffer = nullptr;

    StaticArr<Material, 256> mMaterials{};

    Camera mCamera{};
    Float4 mAmbientLight{0.2f, 0.2f, 0.2f, 1.0f};

    StaticArr<Light, MAX_LIGHTS> mLights{};
    HashTable<StringID, Mesh*> mMeshes{};
    HashTable<StringID, Graphics::Texture*> mTextures{};
    HashTable<StringID, MaterialIndex> mMaterialMap{};
    Math::Mat4 mControllerTransform;

    DrawQueue mDrawQueue{};
};
