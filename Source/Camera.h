#pragma once

#include "Math.h"

struct RenderView
{
    Math::Point3 pos;
    Math::Mat4 worldToView;
    Math::Mat4 viewToProj;
    Math::Mat4 worldToProj;
    Math::Rect rect;
    float aspect;
};

struct CameraSpec
{
    Math::Point3 pos = {0.0f, 0.0f, -3.0f};
    Math::Point3 focus = {0.0f, 0.0f, 1.0f};
    Math::Rect rect = {0.0f, 0.0f, 1.0f, 1.0f};
    float verticalFov = 45.0f;
    float aspect = 16.0f / 9.0f;
    float nearPlane = 0.1f;
    float farPlane = 100.0f;
};

// TODO: eventually this would be attached to some entity
class Camera
{
  public:
    explicit Camera(const CameraSpec& spec = {});

    const Math::Mat4& GetWorldToView() const { return mWorldToView; }
    const Math::Mat4& GetViewToProj() const { return mViewToProj; }
    const Math::Mat4& GetWorldToProj() const { return mWorldToProj; }
    const Math::Point3& GetPos() const { return mPos; }
    float GetNearPlane() const { return mNear; }
    float GetFarPlane() const { return mFar; }

    // TODO: remove this once I change to attach to entity
    void Rotate(float dYaw, float dPitch);

    void Move(Math::Dir3 offset);

  private:
    Math::Mat4 mWorldToView;
    Math::Mat4 mViewToProj;
    Math::Mat4 mWorldToProj;
    Math::Point3 mPos;
    Math::Dir3 mRight;
    Math::Dir3 mUp;
    Math::Dir3 mForward;
    Math::Rect mRect;

    float mYaw;
    float mPitch;
    float mVerticalFov;
    float mAspect;
    float mNear;
    float mFar;
};
