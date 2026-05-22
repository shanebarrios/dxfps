#pragma once

#include "Core/Logger.h"
#include "Graphics/Camera.h"
#include "Graphics/Graphics.h"
#include "Graphics/RenderCommon.h"
#include "Graphics/Scene.h"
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

    void OnResize(int width, int height);

  private:
    void InitPipelines();

    void InitScene();

    void InitMaterials();

    void InitGeometry();

    void InitPrefabs();

    Mesh* LoadMesh(StringID pathId);

    Graphics::Texture* LoadTexture(StringID pathId);

    MaterialIndex LoadMaterial(StringID pathId);

    void InternPaths();

    void SubmitObjects();

    Graphics::Texture* GaussianBlur(Graphics::GraphicsContext* ctx,
                                    Graphics::Texture* in);
    Graphics::Texture* BilateralBlur(Graphics::GraphicsContext* ctx,
                                     Graphics::Texture* in);

    Graphics::Texture* SobelOperator(Graphics::GraphicsContext* ctx,
                                     Graphics::Texture* in);

    void DrawFullScreenQuad(Graphics::GraphicsContext* ctx,
                            Graphics::Texture* tex);
    void DrawFullScreenQuadCombined(Graphics::GraphicsContext* ctx,
                                    Graphics::Texture* tex1,
                                    Graphics::Texture* tex2);
    void DrawRenderables(Graphics::GraphicsContext* ctx,
                         Span<const Renderable> renderables);

    void SetFrameConstants(Graphics::GraphicsContext* ctx);

    void UploadMaterials();

    Material& CreateMaterial(StringID name);

  private:
    Array<Graphics::GPUBuffer*, Graphics::FramesInFlight>
        mFrameConstantBuffers{};
    usize mConstantBufferOffset = 0;

    Graphics::GraphicsContext* mGraphicsContext = nullptr;
    Graphics::ComputeContext* mComputeContext = nullptr;

    Graphics::Texture* mMSAARenderTex = nullptr;
    Graphics::Texture* mScratchTex0 = nullptr;
    Graphics::Texture* mScratchTex1 = nullptr;

    Graphics::Texture* mDepthBuffer = nullptr;
    Graphics::GPUBuffer* mMaterialBuffer = nullptr;

    StaticArr<Material, 256> mMaterials{};

    DynArray<RenderObject> mObjects{};

    HashTable<StringID, String> mStringIdTable{};
    HashTable<StringID, Mesh*> mMeshes{};
    HashTable<StringID, Graphics::Texture*> mTextures{};
    HashTable<StringID, MaterialIndex> mMaterialMap{};
    HashTable<StringID, Graphics::Pipeline*> mPipelines{};

    Camera mCamera{};
    Float4 mAmbientLight{0.2f, 0.2f, 0.2f, 1.0f};

    StaticArr<Light, MAX_LIGHTS> mLights{};

    DrawQueue mDrawQueue{};
};
