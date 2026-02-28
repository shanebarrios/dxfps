#include "Scene.h"
#include "Input.h"
#include "GeometryBuilder.h"
#include "DX12Renderer.h"

Scene::Scene() : mCamera{} {}

void Scene::Update(const Timer& timer)
{
    constexpr float sens = 0.05f;
    constexpr float speed = 5.0f;
    const float dYaw = -Input::GetDeltaMouseX() * sens;
    const float dPitch = -Input::GetDeltaMouseY() * sens;
    mCamera.Rotate(dYaw, dPitch);

    float input[3]{};
    if (Input::IsPressed(KeyCode::W))
        input[2] += 1.0f;
    if (Input::IsPressed(KeyCode::S))
        input[2] -= 1.0f;
    if (Input::IsPressed(KeyCode::A))
        input[0] -= 1.0f;
    if (Input::IsPressed(KeyCode::D))
        input[0] += 1.0f;
    if (Input::IsPressed(KeyCode::Space))
        input[1] += 1.0f;
    if (Input::IsPressed(KeyCode::Ctrl))
        input[1] -= 1.0f;

    // OK because 1.0f - 1.0f is guaranteed to be 0.0f
    if (input[0] != 0.0f || input[2] != 0.0f)
    {
        const float norm =
            Math::Sqrt(input[0] * input[0] + input[2] * input[2]);
        input[0] /= norm;
        input[2] /= norm;
    }
    const float factor = speed * timer.GetDeltaTime();
    auto basis = mCamera.GetBasis();

    const Math::Dir3 translate =
        (input[0] * factor * basis.x) +
        (input[1] * factor * Math::Dir3{0.0, 1.0f, 0.0f}) +
        (input[2] * factor * basis.z);
    mCamera.SetPos(mCamera.GetPos() + translate);

    // const float intensity = (Math::Sin(timer.GetTotalTime()) + 1.0f) * 0.5f;
    // mLights[0].strength = Math::Float3{intensity, intensity, intensity};
    const float theta =
        Math::Sin(timer.GetTotalTime() * 0.5f) * Math::PI / 3.0f +
        Math::PI / 2.0f;
    mLights[0].direction = {-Math::Cos(theta), -Math::Sin(theta), 0.0f};
}

SceneManager::SceneManager() : mScene{} {}

void SceneManager::Init()
{
    const CPUGeometry cube = GeometryBuilder::BuildCube();
    const CPUGeometry cylinder =
        GeometryBuilder::BuildCylinder(2.0f, 1.0f, 10.0f, 100, 100);
    const CPUGeometry sphere = GeometryBuilder::BuildGeosphere(4);
    CPUGeometry grid = GeometryBuilder::BuildGrid(50.0f, 50.0f, 100, 100);

    auto heightFun = [](float x, float z) -> float {
        return 0.3f * z * Math::Sin(0.1f * x) + 0.3f * x * Math::Cos(0.1f * z);
    };

    auto partialX = [](float x, float z) -> float {
        return 0.03f * z * Math::Cos(0.1f * x) + 0.3f * Math::Cos(0.1f * z);
    };

    auto partialZ = [](float x, float z) -> float {
        return 0.3f * Math::Sin(0.1f * x) - 0.03f * x * Math::Sin(0.1f * z);
    };

    for (Vertex& vertex : grid.vertices)
    {
        vertex.pos.y = heightFun(vertex.pos.x, vertex.pos.z);
        vertex.normal = {-partialX(vertex.pos.x, vertex.pos.z), 1.0f,
                         -partialZ(vertex.pos.x, vertex.pos.z)};
    }

    const MeshGeometry geomCylinder =
        gRenderSystem.AllocStaticGeometry(cylinder);
    const MeshGeometry geomCube = gRenderSystem.AllocStaticGeometry(cube);
    const MeshGeometry geomSphere = gRenderSystem.AllocStaticGeometry(sphere);
    const MeshGeometry geomGrid = gRenderSystem.AllocStaticGeometry(grid);

    const MaterialHandle material = gRenderSystem.AllocStaticMaterial({
        .diffuseAlbedo = {0.1f, 0.6f, 0.2f, 1.0f},
        .fresnelR0 = {0.01f, 0.01f, 0.01f},
        .roughness = 0.125f
    });

    gRenderSystem.FinishUploads();
    mScene.mObjects.Append(Renderable{.geometry = geomCylinder,
                                      .transform = Math::Mat4::Identity(),
                                      .material = material});
    mScene.mObjects.Append(
        Renderable{.geometry = geomCube,
                   .transform = Math::Mat4::Translate(3.0f, 0.0f, 5.0f),
                   .material = material});
    mScene.mObjects.Append(
        Renderable{.geometry = geomSphere,
                   .transform = Math::Mat4::Translate(-4.0f, 0.0f, 3.0f),
                   .material = material});
    mScene.mObjects.Append(
        Renderable{.geometry = geomGrid,
                   .transform = Math::Mat4::Translate(0.0f, -2.0f, 0.0f),
                   .material = material});

    mScene.mLights[0] =
        CreateDirectionalLight({1.0f, 0.8f, 0.8f}, {0.0f, -0.8f, 0.1f});
    mScene.mLightCount = 1;
    mScene.mAmbientLight = {0.2f, 0.2f, 0.2f, 1.0f};
}

void SceneManager::Shutdown() {}
