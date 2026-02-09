#include "Camera.h"

Camera::Camera(const CameraSpec& spec)
    : mPos{spec.pos}, mRect{spec.rect}, mVerticalFov{spec.verticalFov},
      mAspect{spec.aspect}, mNear{spec.near}, mFar{spec.far}
{
    const FastVec eye = FastVec::FromPoint3(mPos);
    const FastVec focus = FastVec::FromPoint3(spec.focus);
    const FastVec worldUp{0.0f, 1.0f, 0.0f, 0.0f};
    const FastVec forward = Vec3Normalized(focus - eye);
    const FastVec right = Vec3Normalized(Vec3Cross(worldUp, forward));
    const FastVec up = Vec3Cross(forward, right);

    mForward = forward;
    mRight = right;
    mUp = up;

    mYaw = RadsToDegs(std::atan2f(mForward.z, mForward.x));
    mPitch = RadsToDegs(std::atan2f(
        mForward.y,
        std::sqrtf(mForward.z * mForward.z + mForward.x * mForward.x)));
}

RenderView Camera::GetRenderView() const
{
    const FastMat worldToView = FastMat::InvFrame(
        FastVec::FromDir3(mRight), FastVec::FromDir3(mUp),
        FastVec::FromDir3(mForward), FastVec::FromPoint3(mPos));
    const FastMat viewToProj =
        FastMat::Projection(DegsToRads(mVerticalFov), mNear, mFar, mAspect);
    const FastMat worldToProj = Mat4Multiply(worldToView, viewToProj);
    return RenderView{.pos = mPos,
                      .worldToView = worldToView,
                      .viewToProj = viewToProj,
                      .worldToProj = worldToProj,
                      .rect = mRect,
                      .aspect = mAspect};
}

void Camera::Rotate(float dYaw, float dPitch)
{
    constexpr float yawDriftMax = 360.0f * 10;
    mYaw += dYaw;
    mPitch = Clamp(mPitch + dPitch, -89.0f, 89.0f);
    if (mYaw > yawDriftMax)
    {
        mYaw -= yawDriftMax;
    }
    if (mYaw < yawDriftMax)
    {
        mYaw += yawDriftMax;
    }
    const float cosYaw = std::cosf(DegsToRads(mYaw));
    const float sinYaw = std::sinf(DegsToRads(mYaw));
    const float cosPitch = std::cosf(DegsToRads(mPitch));
    const float sinPitch = std::sinf(DegsToRads(mPitch));
    const FastVec forward = {cosYaw * cosPitch, sinPitch, sinYaw * cosPitch,
                             0.0f};
    const FastVec worldUp{0.0f, 1.0f, 0.0f, 0.0f};
    const FastVec right = Vec3Normalized(Vec3Cross(worldUp, forward));
    const FastVec up = Vec3Cross(forward, right);

    mRight = right;
    mUp = up;
    mForward = forward;
}

void Camera::Move(Vec3f offset)
{
    FastVec pos = FastVec::FromPoint3(mPos);
    pos += offset.x * FastVec::FromDir3(mRight);
    pos += offset.y * FastVec::FromDir3(mUp);
    pos += offset.z * FastVec::FromDir3(mForward);
    mPos = pos;
}
