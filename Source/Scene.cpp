#include "Scene.h"
#include "Input.h"
#include "Platform.h"

Scene::Scene() : mCamera{} {}

void Scene::Update(float deltaTime)
{
    constexpr float sens = 0.05f;
    constexpr float speed = 5.0f;
    const float dYaw = -Input::GetDeltaMouseX() * sens;
    const float dPitch = -Input::GetDeltaMouseY() * sens;
    mCamera.Rotate(dYaw, dPitch);

    Vec3f input = {};
    if (Input::IsPressed(KeyCode::W))
    {
        input.z += 1.0f;
    }
    if (Input::IsPressed(KeyCode::S))
    {
        input.z -= 1.0f;
    }
    if (Input::IsPressed(KeyCode::A))
    {
        input.x -= 1.0f;
    }
    if (Input::IsPressed(KeyCode::D))
    {
        input.x += 1.0f;
    }
    if (Input::IsPressed(KeyCode::Space))
    {
        input.y += 1.0f;
    }
    if (Input::IsPressed(KeyCode::Ctrl))
    {
        input.y -= 1.0f;
    }

    // OK because 1.0f - 1.0f is guaranteed to be 0.0f
    if (input.x == 0.0f && input.y == 0.0f && input.z == 0.0f)
        return;

    const FastVec offset =
        speed * deltaTime * Vec3Normalized(FastVec::FromDir3(input));
    const Vec3f tmp = offset;
    mCamera.Move(offset);
}

SceneManager::SceneManager() : mScene{} {}

void SceneManager::Init() {}

void SceneManager::Shutdown() {}
