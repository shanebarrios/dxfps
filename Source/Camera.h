#pragma once

#include "Math.h"

struct RenderView
{
    Vec3f pos;
    Mat4f worldToView;
    Mat4f viewToProj;
    Mat4f worldToProj;
    Rect rect;
    float aspect;
};

struct CameraSpec
{
    Vec3f pos = {0.0f, 0.0f, -3.0f};
    Vec3f focus = {0.0f, 0.0f, 1.0f};
    Rect rect = {0.0f, 0.0f, 1.0f, 1.0f};
    float verticalFov = 45.0f;
    float aspect = 16.0f / 9.0f;
    float near = 0.1f;
    float far = 100.0f;
};

// TODO: eventually this would be attached to some entity
class Camera
{
  public:
    explicit Camera(const CameraSpec& spec = {});

    RenderView GetRenderView() const;

    // TODO: remove this once I change to attach to entity
    void Rotate(float dYaw, float dPitch);

    void Move(Vec3f offset);

  private:
    Vec3f mPos;
    Vec3f mRight;
    Vec3f mUp;
    Vec3f mForward;
    Rect mRect;

    float mYaw;
    float mPitch;
    float mVerticalFov;
    float mAspect;
    float mNear;
    float mFar;
};
