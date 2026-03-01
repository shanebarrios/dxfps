#pragma once

#include "Array.h"
#include "Camera.h"
#include "DynArray.h"
#include "Light.h"
#include "RenderCommon.h"
#include "Timer.h"

class SceneManager;

class Scene
{
  public:
    Scene();

    void Update(const Timer& timer);

    const Camera& GetCamera() const { return mCamera; }

    const DynArray<Renderable>& GetObjects() const { return mOpaqueObjects; }

    const Array<Light, MAX_LIGHTS>& GetLights() const { return mLights; }

    i32 GetLightCount() const { return mLightCount; }

    const Math::Float4& GetAmbientLight() const { return mAmbientLight; }

    friend class SceneManager;

  private:
    Camera mCamera;
    DynArray<Renderable> mOpaqueObjects;
    DynArray<Renderable> mTransparentObjects;
    Math::Float4 mAmbientLight;
    Array<Light, MAX_LIGHTS> mLights;
    i32 mLightCount = 0;
};

class SceneManager
{
  public:
    SceneManager();
    Scene& GetActiveScene() { return mScene; }

    void Init();

    void Shutdown();

  private:
    Scene mScene;
};

inline SceneManager gSceneManager;
