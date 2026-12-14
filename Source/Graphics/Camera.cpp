#include "Graphics/Camera.h"

Camera::Camera(const CameraSpec& spec)
{
    Init(spec);
}

void Camera::Init(const CameraSpec& spec) 
{
    mPos = spec.pos;
    mRect = spec.rect;
    mVerticalFov = spec.verticalFov;
    mAspect = spec.aspect;
    mNear = spec.nearPlane;
    mFar = spec.farPlane;
    const Math::Dir3 worldUp{0.0f, 1.0f, 0.0f};
    const Math::Dir3 forward = Math::Normalized(spec.focus - spec.pos);

    mYaw = Math::RadsToDegs(Math::ATan2(forward.GetZ(), forward.GetX()));
    mPitch = Math::RadsToDegs(Math::ATan2(
        forward.GetY(), Math::Sqrt(forward.GetZ() * forward.GetZ() +
                                   forward.GetX() * forward.GetX())));
    mWorldToView = Math::Mat4::LookAt(mPos, spec.focus, worldUp);
    mViewToProj = Math::Mat4::Projection(Math::DegsToRads(mVerticalFov), mNear,
                                         mFar, mAspect);
    mWorldToProj = mWorldToView * mViewToProj;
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
    mWorldToView =
        Math::Mat4::LookAt(mPos, mPos + forward, Math::Dir3{0.0f, 1.0f, 0.0f});
    mWorldToProj = mWorldToView * mViewToProj;
}

Tuple3<Math::Dir3> Camera::GetBasis() const
{
    const Math::Mat4 m = Math::Transpose(mWorldToView);
    return {.x = Math::Dir3{m.rows[0]},
            .y = Math::Dir3{m.rows[1]},
            .z = Math::Dir3{m.rows[2]}};
}

void Camera::SetPos(const Math::Point3& pos)
{
    mPos = pos;
}
