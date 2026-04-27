// #pragma once
//
// #include "Array.h"
// #include "Camera.h"
// #include "DynArray.h"
// #include "Light.h"
// #include "RenderCommon.h"
// #include "Span.h"
// #include "Timer.h"
//
// class SceneManager;
//
// struct Fog
// {
//     float start;
//     float range;
//     Math::Float3 color;
// };
//
// class Scene
// {
//   public:
//     Scene();
//
//     void Update(const Timer& timer);
//
//     const Camera& GetCamera() const { return mCamera; }
//
//     Span<const Renderable> GetObjects() const { return mOpaqueObjects; }
//
//     Span<const Light> GetLights() const
//     {
//         return {mLights.Data(), static_cast<usize>(mLightCount)};
//     }
//
//     const Math::Float4& GetAmbientLight() const { return mAmbientLight; }
//
//     const Fog& GetFog() const { return mFog; }
//
//     friend class SceneManager;
//
//   private:
//     Camera mCamera;
//     DynArray<Renderable> mOpaqueObjects;
//     DynArray<Renderable> mTransparentObjects;
//     Math::Float4 mAmbientLight;
//     Array<Light, MaxLights> mLights;
//     Fog mFog;
//     i32 mLightCount = 0;
// };
//
// class SceneManager
// {
//   public:
//     SceneManager();
//     Scene& GetActiveScene() { return mScene; }
//
//     void Init();
//
//     void Shutdown();
//
//   private:
//     Scene mScene;
// };
//
// inline SceneManager gSceneManager;
