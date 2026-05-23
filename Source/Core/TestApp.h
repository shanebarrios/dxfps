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

    void DrawScene();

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

    void SetFrameConstants(Graphics::GraphicsContext* ctx);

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

    HashTable<StringID, Graphics::Pipeline*> mPipelines{};

    Scene mScene{};
};
