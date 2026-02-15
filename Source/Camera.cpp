#include "Camera.h"
#include "Platform.h"

Camera::Camera(const CameraSpec& spec)
    : mPos{spec.pos}, mRect{spec.rect}, mVerticalFov{spec.verticalFov},
      mAspect{spec.aspect}, mNear{spec.nearPlane}, mFar{spec.farPlane}
{
    const Math::Dir3 worldUp{0.0f, 1.0f, 0.0f};
    const Math::Dir3 forward = Math::Normalized(spec.focus - spec.pos);
    const Math::Dir3 right = Math::Normalized(Math::Cross(worldUp, forward));
    const Math::Dir3 up = Math::Cross(forward, right);

    mForward = forward;
    mRight = right;
    mUp = up;

    mYaw = Math::RadsToDegs(Math::ATan2(mForward.GetZ(), mForward.GetX()));
    mPitch = Math::RadsToDegs(Math::ATan2(
        mForward.GetY(), std::sqrtf(mForward.GetZ() * mForward.GetZ() +
                                    mForward.GetX() * mForward.GetX())));
    mWorldToView = Math::Mat4::LookAt(mPos, spec.focus, worldUp);
    mViewToProj = Math::Mat4::Projection(mVerticalFov, mNear, mFar, mAspect);
    mWorldToProj = mWorldToView * mViewToProj;
}

RenderView Camera::GetRenderView() const
{
    return RenderView{.pos = mPos,
                      .worldToView = mWorldToView,
                      .viewToProj = mViewToProj,
                      .worldToProj = mWorldToProj,
                      .rect = mRect,
                      .aspect = mAspect};
}

void Camera::Rotate(float dYaw, float dPitch)
{
    constexpr float yawDriftMax = 360.0f * 10;
    mYaw += dYaw;
    mPitch = Math::Clamp(mPitch + dPitch, -89.0f, 89.0f);
    if (mYaw > yawDriftMax)
    {
        mYaw -= yawDriftMax;
    }
    if (mYaw < yawDriftMax)
    {
        mYaw += yawDriftMax;
    }
    const float cosYaw = Math::Cos(Math::DegsToRads(mYaw));
    const float sinYaw = Math::Sin(Math::DegsToRads(mYaw));
    const float cosPitch = Math::Cos(Math::DegsToRads(mPitch));
    const float sinPitch = Math::Sin(Math::DegsToRads(mPitch));
    const Math::Dir3 forward = {cosYaw * cosPitch, sinPitch, sinYaw * cosPitch};
    const Math::Dir3 worldUp{0.0f, 1.0f, 0.0f};
    const Math::Dir3 right = Math::Normalized(Math::Cross(worldUp, forward));
    const Math::Dir3 up = Math::Cross(forward, right);

    mRight = right;
    mUp = up;
    mForward = forward;
    mWorldToView =
        Math::Mat4::LookAt(mPos, mPos + mForward, Math::Dir3{0.0f, 1.0f, 0.0f});
    mWorldToProj = mWorldToView * mViewToProj;
}

void Camera::Move(Math::Dir3 offset)
{
    mPos += offset.GetX() * mRight;
    mPos += offset.GetY() * mUp;
    mPos += offset.GetZ() * mForward;
    mWorldToView =
        Math::Mat4::LookAt(mPos, mPos + mForward, Math::Dir3{0.0f, 1.0f, 0.0f});
    mWorldToProj = mWorldToView * mViewToProj;
}
