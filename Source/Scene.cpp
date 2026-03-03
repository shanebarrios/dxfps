#include "Scene.h"
#include "DX12Renderer.h"
#include "GeometryBuilder.h"
#include "Input.h"
#include "Texture.h"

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
        Math::Sin(timer.GetTotalTime() * 0.5f) * Math::Pi / 3.0f +
        Math::Pi / 2.0f;
    mLights[0].direction = {-Math::Cos(theta), -Math::Sin(theta), 0.0f};

    mOpaqueObjects[2].texTransform =
        Math::Mat4::Scale(4.0f, 4.0f, 4.0f) *
        Math::Mat4::Translate(0.1f * timer.GetTotalTime(),
                              0.02f * timer.GetTotalTime(), 0.0f);
}

SceneManager::SceneManager() : mScene{} {}

void SceneManager::Init()
{
    const CPUGeometry cube = GeometryBuilder::BuildCube();
    const CPUGeometry cylinder =
        GeometryBuilder::BuildCylinder(2.0f, 1.0f, 10.0f, 100, 100);
    const CPUGeometry sphere = GeometryBuilder::BuildGeosphere(4);
    CPUGeometry grid = GeometryBuilder::BuildGrid(100.0f, 100.0f, 100, 100);
    const CPUGeometry plane = GeometryBuilder::BuildGrid(100.0f, 100.0f, 1, 1);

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

    const MeshGeometry geomCube =
        gGraphicsDevice.UploadMesh(cube.vertices, cube.indices);
    const MeshGeometry geomGrid =
        gGraphicsDevice.UploadMesh(grid.vertices, grid.indices);
    const MeshGeometry geomPlane =
        gGraphicsDevice.UploadMesh(plane.vertices, plane.indices);
    DX12::Texture* grassTex = DX12::LoadTextureFromDDS("grass.dds");
    DX12::Texture* crateTex = DX12::LoadTextureFromDDS("WireFence.dds");
    DX12::Texture* waterTex = DX12::LoadTextureFromDDS("water1.dds");

    const MaterialHandle grassMaterial = gRenderSystem.AllocStaticMaterial(
        {.texTransform = Math::Mat4::Identity(),
         .color = {1.0f, 1.0f, 1.0f, 1.0f},
         .fresnelR0 = {0.01f, 0.01f, 0.01f},
         .albedoIndex = grassTex->descriptorIndex,
         .roughness = 0.6f});

    const MaterialHandle crateMaterial = gRenderSystem.AllocStaticMaterial(
        {.texTransform = Math::Mat4::Identity(),
         .color = {1.0f, 1.0f, 1.0f, 1.0f},
         .fresnelR0 = {0.02f, 0.02f, 0.2f},
         .albedoIndex = crateTex->descriptorIndex,
         .roughness = 0.3f});

    const MaterialHandle waterMaterial = gRenderSystem.AllocStaticMaterial(
        {.texTransform = Math::Mat4::Identity(),
         .color = {1.0f, 1.0f, 1.0f, 1.0f},
         .fresnelR0 = {0.1f, 0.1f, 0.1f},
         .albedoIndex = waterTex->descriptorIndex,
         .roughness = 0.05f});

    gGraphicsDevice.FinishUploads();
    mScene.mOpaqueObjects.Append(
        Renderable{.transform = Math::Mat4::Translate(3.0f, 0.0f, 5.0f),
                   .texTransform = Math::Mat4::Identity(),
                   .geometry = geomCube,
                   .material = crateMaterial});
    mScene.mOpaqueObjects.Append(
        Renderable{.transform = Math::Mat4::Translate(0.0f, -2.0f, 0.0f),
                   .texTransform = Math::Mat4::Scale(8.0f, 8.0f, 8.0f),
                   .geometry = geomGrid,
                   .material = grassMaterial});
    mScene.mOpaqueObjects.Append(
        Renderable{.transform = Math::Mat4::Translate(0.0f, -3.0f, 0.0f),
                   .texTransform = Math::Mat4::Scale(160.0f, 160.0f, 160.0f),
                   .geometry = geomPlane,
                   .material = waterMaterial});

    mScene.mLights[0] =
        CreateDirectionalLight({1.0f, 1.0f, 1.0f}, {0.0f, -0.8f, 0.1f});
    mScene.mLightCount = 1;
    mScene.mAmbientLight = {0.2f, 0.2f, 0.2f, 1.0f};

    mScene.mFog = {10.0f, 50.0f, {1.0f, 1.0f, 1.0f}};
}

void SceneManager::Shutdown() {}
