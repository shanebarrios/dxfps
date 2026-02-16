#pragma once

#include "Camera.h"
#include "DynArray.h"
#include "RenderCommon.h"

class SceneManager;

class Scene
{
  public:
    Scene();

    void Update(float deltaTime);

    const Camera& GetCamera() const { return mCamera; }

    const DynArray<Renderable>& GetObjects() const { return mObjects; }

    friend class SceneManager;

  private:
    Camera mCamera;
    DynArray<Renderable> mObjects;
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
