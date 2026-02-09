#pragma once

#include "Camera.h"

class Scene
{
  public:
    Scene();

    void Update(float deltaTime);

    RenderView GetRenderView() const { return mCamera.GetRenderView(); }

  private:
    Camera mCamera;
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
