#include "Scene.h"
#include "Input.h"
#include "GeometryBuilder.h"
#include "DX12Renderer.h"

Scene::Scene() : mCamera{} {}

void Scene::Update(float deltaTime)
{
    constexpr float sens = 0.05f;
    constexpr float speed = 5.0f;
    const float dYaw = -Input::GetDeltaMouseX() * sens;
    const float dPitch = -Input::GetDeltaMouseY() * sens;
    mCamera.Rotate(dYaw, dPitch);

    float input[3]{};
    if (Input::IsPressed(KeyCode::W))
    {
        input[2] += 1.0f;
    }
    if (Input::IsPressed(KeyCode::S))
    {
        input[2] -= 1.0f;
    }
    if (Input::IsPressed(KeyCode::A))
    {
        input[0] -= 1.0f;
    }
    if (Input::IsPressed(KeyCode::D))
    {
        input[0] += 1.0f;
    }
    if (Input::IsPressed(KeyCode::Space))
    {
        input[1] += 1.0f;
    }
    if (Input::IsPressed(KeyCode::Ctrl))
    {
        input[1] -= 1.0f;
    }

    // OK because 1.0f - 1.0f is guaranteed to be 0.0f
    if (input[0] == 0.0f && input[1] == 0.0f && input[2] == 0.0f)
        return;

    const Math::Dir3 offset =
        speed * deltaTime *
        Math::Normalized(Math::Dir3{input[0], input[1], input[2]});
    mCamera.Move(offset);
}

SceneManager::SceneManager() : mScene{} {}

void SceneManager::Init()
{
    const CPUGeometry cpuGeom = GeometryBuilder::BuildCube();
    const MeshGeometry geom = gRenderSystem.AllocStaticGeometry(cpuGeom);
    gRenderSystem.FinishUploads();
    mScene.mObjects.Append(
        Renderable{.geometry = geom, .transform = Math::Mat4::Identity()});
}

void SceneManager::Shutdown() {}
