#include "TestApp.h"
#include "File.h"
#include "GeometryBuilder.h"
#include "GraphicsDevice.h"
#include "Input.h"
#include "ObjLoader.h"
#include "Texture.h"
#include "Timer.h"

using namespace Graphics;

void TestApp::Init()
{
    gGraphicsDevice.Init();

    InitPipelines();

    for (GPUBuffer*& buf : mFrameConstantBuffers)
    {
        buf = gGraphicsDevice.CreateBuffer({.size = TempBufferSize,
                                            .stride = 0,
                                            .viewFlags = BufferView_None,
                                            .access = BufferAccess::Upload});
    }

    const TextureDesc desc{
        .resourceDesc = {.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D,
                         .Alignment = 0,
                         .Width = gGraphicsDevice.GetDisplayWidth(),
                         .Height = gGraphicsDevice.GetDisplayHeight(),
                         .DepthOrArraySize = 1,
                         .MipLevels = 1,
                         .Format = DXGI_FORMAT_D24_UNORM_S8_UINT,
                         .SampleDesc = {.Count = 1, .Quality = 0},
                         .Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN,
                         .Flags = D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL},
        .viewFlags = TextureView_Dsv};
    mDepthBuffer = gGraphicsDevice.CreateTexture(desc, nullptr);

    const BufferDesc materialDesc{.size = sizeof(Material) * 256,
                                  .stride = sizeof(Material),
                                  .viewFlags = BufferView_Srv,
                                  .access = BufferAccess::Upload};

    mMaterialBuffer = gGraphicsDevice.CreateBuffer(materialDesc);
    mGraphicsContext = gGraphicsDevice.CreateGraphicsContext();

    InitScene();
}

void TestApp::Shutdown()
{
    gGraphicsDevice.WaitIdle();
    gGraphicsDevice.DestroyPipeline(mOpaquePipeline);

    for (GPUBuffer* buf : mFrameConstantBuffers)
    {
        gGraphicsDevice.DestroyBuffer(buf);
    }

    gGraphicsDevice.DestroyContext(mGraphicsContext);
    gGraphicsDevice.DestroyTexture(mDepthBuffer);
    gGraphicsDevice.DestroyBuffer(mMaterialBuffer);

    for (auto [_, tex] : mTextures)
    {
        gGraphicsDevice.DestroyTexture(tex);
    }
    for (auto [_, mesh] : mMeshes)
    {
        delete mesh;
    }

    gGraphicsDevice.Shutdown();
}
void TestApp::InitScene()
{
    ObjLoader loader{};
    loader.LoadFromFile(ASSET_ROOT "/Models/Gamepad/Gamepad.obj");

    mMeshes["gamepad"_sid] =
        CreateMesh(loader.GetVertices(), loader.GetIndices());

    const Material mat{.specular = {1.0f, 1.0f, 1.0f},
                       .diffuse = {1.0f, 1.0f, 1.0f},
                       .ambient = {0.5f, 0.5f, 0.5f},
                       .shininess = 32};

    const MaterialHandle handle = UploadMaterialGPU(mat);

    gGraphicsDevice.GetUploadBuffer().Flush();

    mObjects.Append(Renderable{.transform = Math::Mat4::Identity(),
                               .mesh = mMeshes["gamepad"_sid],
                               .material = handle});

    const auto dir = Math::Normalized({0.0f, -0.8f, 0.1f});

    mLights.Append(Light{.type = LightType::Directional,
                         .specular = {1.0f, 0.0f, 0.0f},
                         .diffuse = {0.0f, 1.0f, 0.0f},
                         .direction = Math::Float3::FromVector(dir)});
}

void TestApp::Update(const Timer& timer)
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

    // const float theta =
    //     Math::Sin(timer.GetTotalTime() * 0.5f) * Math::Pi / 3.0f +
    //     Math::Pi / 2.0f;
    // mLights[0].direction = {-Math::Cos(theta), -Math::Sin(theta), 0.0f};
}

void TestApp::Render()
{
    gGraphicsDevice.BeginFrame();
    mConstantBufferOffset = 0;
    mGraphicsContext->Reset();

    Texture* backbuffer = gGraphicsDevice.GetBackbuffer();

    mGraphicsContext->InsertBarrier(backbuffer,
                                    D3D12_RESOURCE_STATE_RENDER_TARGET);
    const Viewport viewport{
        .rect = {0.0f, 0.0f,
                 static_cast<float>(gGraphicsDevice.GetDisplayWidth()),
                 static_cast<float>(gGraphicsDevice.GetDisplayHeight())},
        .minDepth = 0.0f,
        .maxDepth = 1.0f};
    mGraphicsContext->SetViewports({&viewport, 1});

    const Math::RectInt scissors{
        .x = 0,
        .y = 0,
        .width = static_cast<int>(gGraphicsDevice.GetDisplayWidth()),
        .height = static_cast<int>(gGraphicsDevice.GetDisplayHeight())};
    mGraphicsContext->SetScissorRects({&scissors, 1});

    mGraphicsContext->ClearRenderTarget(
        backbuffer, RGBA32F{.r = 0.2f, .g = 0.2f, .b = 0.2f, .a = 1.0f});
    mGraphicsContext->ClearDepthStencil(mDepthBuffer, 1.0f, 0);

    mGraphicsContext->SetRenderTargets({&backbuffer, 1}, mDepthBuffer);
    mGraphicsContext->SetPipeline(mOpaquePipeline);
    mGraphicsContext->SetTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    SetFrameConstants();

    Draw(mObjects);

    mGraphicsContext->InsertBarrier(gGraphicsDevice.GetBackbuffer(),
                                    D3D12_RESOURCE_STATE_PRESENT);
    gGraphicsDevice.SubmitContext(mGraphicsContext);
    gGraphicsDevice.EndFrame();
    gGraphicsDevice.Present();
}

void TestApp::SetFrameConstants(bool mirrored)
{
    (int)mirrored;
    const auto view = mCamera.GetWorldToView();
    const auto invView = Math::RTInverse(view);
    const auto proj = mCamera.GetViewToProj();
    const auto invProj = Math::InverseProjection(proj);
    const auto viewProj = mCamera.GetWorldToProj();

    FrameConstants constants{};
    constants.view = view;
    constants.invView = invView;
    constants.proj = proj;
    constants.invProj = invProj;
    constants.viewProj = viewProj;
    constants.invViewProj = Math::Mult(invProj, invView);
    constants.eyePos = Math::Float4::FromVector(mCamera.GetPos());
    constants.renderTargetSize = {
        static_cast<float>(gGraphicsDevice.GetDisplayWidth()),
        static_cast<float>(gGraphicsDevice.GetDisplayHeight())};
    constants.invRenderTargetSize = {
        static_cast<float>(1.0f / gGraphicsDevice.GetDisplayWidth()),
        static_cast<float>(1.0f / gGraphicsDevice.GetDisplayHeight())};
    constants.nearPlane = mCamera.GetNearPlane();
    constants.farPlane = mCamera.GetFarPlane();
    constants.totalTime = 0;
    constants.deltaTime = 0;
    constants.ambientLight = mAmbientLight;
    constants.numLights = static_cast<i32>(mLights.Size());
    constants.materialBufferIndex = mMaterialBuffer->srvDescriptor.index;

    std::memcpy(&constants.lights, mLights.Data(),
                mLights.Size() * sizeof(Light));

    std::memcpy(mFrameConstantBuffers[gGraphicsDevice.GetFrameIndex()]->mapped,
                &constants, sizeof(FrameConstants));

    mGraphicsContext->SetConstantBuffer(
        1, mFrameConstantBuffers[gGraphicsDevice.GetFrameIndex()],
        mConstantBufferOffset);
    mConstantBufferOffset += AlignUp<usize>(sizeof(constants), 256);
}

void TestApp::Draw(Span<const Renderable> objects)
{
    for (usize i = 0; i < objects.Size(); i++)
    {
        const Renderable& object = objects[i];
        const ObjectPushConstants objConstants = {
            .transform = object.transform,
            .vertexBufferIndex = object.mesh->vertexBuffer->srvDescriptor.index,
            .materialIndex = static_cast<u32>(object.material)};

        mGraphicsContext->SetIndexBuffer(object.mesh->indexBuffer);
        mGraphicsContext->SetPushConstants(0, &objConstants,
                                           sizeof(objConstants), 0);
        mGraphicsContext->DrawIndexedInstanced(object.mesh->indexCount, 1, 0, 0,
                                               0);
    }
}

void TestApp::InitPipelines()
{
    const ArenaScope scope{gScratchAllocator};

    const FileData vsData = FileSystem::Get().ReadBinaryEntire(
        "Shaders\\Basic_vs.cso", gScratchAllocator);
    const FileData psData = FileSystem::Get().ReadBinaryEntire(
        "Shaders\\Basic_ps.cso", gScratchAllocator);
    ASSERT(vsData.mem && psData.mem);

    const GraphicsPipelineDesc desc{
        .vertexShader = {.type = ShaderType::Vertex,
                         .code = vsData.mem,
                         .codeSize = vsData.size},
        .pixelShader = {.type = ShaderType::Pixel,
                        .code = psData.mem,
                        .codeSize = psData.size},
        .rasterizerDesc = {.FillMode = D3D12_FILL_MODE_SOLID,
                           .CullMode = D3D12_CULL_MODE_NONE,
                           .FrontCounterClockwise = FALSE,
                           .DepthBias = 0,
                           .DepthBiasClamp = 0.0f,
                           .SlopeScaledDepthBias = 0.0f,
                           .DepthClipEnable = TRUE,
                           .MultisampleEnable = FALSE,
                           .AntialiasedLineEnable = FALSE,
                           .ForcedSampleCount = 0,
                           .ConservativeRaster =
                               D3D12_CONSERVATIVE_RASTERIZATION_MODE_OFF},
        .blendDesc = {.AlphaToCoverageEnable = FALSE,
                      .IndependentBlendEnable = FALSE,
                      .RenderTarget = {{.BlendEnable = FALSE,
                                        .LogicOpEnable = FALSE,
                                        .SrcBlend = D3D12_BLEND_ONE,
                                        .DestBlend = D3D12_BLEND_ZERO,
                                        .BlendOp = D3D12_BLEND_OP_ADD,
                                        .SrcBlendAlpha = D3D12_BLEND_ONE,
                                        .DestBlendAlpha = D3D12_BLEND_ZERO,
                                        .BlendOpAlpha = D3D12_BLEND_OP_ADD,
                                        .LogicOp = D3D12_LOGIC_OP_NOOP,
                                        .RenderTargetWriteMask =
                                            D3D12_COLOR_WRITE_ENABLE_ALL}}},
        .depthStencilDesc =
            {.DepthEnable = TRUE,
             .DepthWriteMask = D3D12_DEPTH_WRITE_MASK_ALL,
             .DepthFunc = D3D12_COMPARISON_FUNC_LESS,
             .StencilEnable = FALSE,
             .StencilReadMask = D3D12_DEFAULT_STENCIL_READ_MASK,
             .StencilWriteMask = D3D12_DEFAULT_STENCIL_WRITE_MASK,
             .FrontFace = {.StencilFailOp = D3D12_STENCIL_OP_KEEP,
                           .StencilDepthFailOp = D3D12_STENCIL_OP_KEEP,
                           .StencilPassOp = D3D12_STENCIL_OP_KEEP,
                           .StencilFunc = D3D12_COMPARISON_FUNC_ALWAYS},
             .BackFace = {.StencilFailOp = D3D12_STENCIL_OP_KEEP,
                          .StencilDepthFailOp = D3D12_STENCIL_OP_KEEP,
                          .StencilPassOp = D3D12_STENCIL_OP_KEEP,
                          .StencilFunc = D3D12_COMPARISON_FUNC_ALWAYS}},
        .renderTargetFormats = {DX12::BackBufferFormat},
        .numRenderTargets = 1,
        .sampleDesc = {.Count = 1, .Quality = 0},
        .topology = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE};

    mOpaquePipeline = gGraphicsDevice.CreateGraphicsPipeline(desc);
}

MaterialHandle TestApp::UploadMaterialGPU(const Material& material)
{
    ASSERT(mNumMaterials < 256);
    std::memcpy(mMaterialBuffer->mapped + mNumMaterials * sizeof(Material),
                &material, sizeof(material));
    return mNumMaterials++;
}

Mesh* TestApp::CreateMesh(Span<const Vertex> vertices, Span<const u16> indices)
{
    const usize vertexSize = vertices.Size() * sizeof(Vertex);
    const usize indexSize = indices.Size() * sizeof(u16);

    GPUBuffer* vertexBuffer =
        gGraphicsDevice.CreateBuffer({.size = vertexSize,
                                      .stride = sizeof(Vertex),
                                      .viewFlags = BufferView_Srv,
                                      .access = BufferAccess::GPULocal});
    vertexBuffer->resource->SetName(L"VB");

    GPUBuffer* indexBuffer =
        gGraphicsDevice.CreateBuffer({.size = indexSize,
                                      .stride = sizeof(u16),
                                      .viewFlags = BufferView_None,
                                      .access = BufferAccess::GPULocal});

    const UploadContext ctx =
        gGraphicsDevice.GetUploadBuffer().ResourceUploadBegin(
            vertexSize + indexSize, 0);
    std::memcpy(ctx.mapped, vertices.Data(), vertexSize);
    std::memcpy(ctx.mapped + vertexSize, indices.Data(), indexSize);
    ctx.cmdList->CopyBufferRegion(vertexBuffer->resource, 0, ctx.buffer,
                                  ctx.bufferOffset, vertexSize);
    ctx.cmdList->CopyBufferRegion(indexBuffer->resource, 0, ctx.buffer,
                                  ctx.bufferOffset + vertexSize, indexSize);
    gGraphicsDevice.GetUploadBuffer().ResourceUploadSubmit(ctx);

    return new Mesh{.vertexBuffer = vertexBuffer,
                    .indexBuffer = indexBuffer,
                    .indexCount = static_cast<u32>(indices.Size())};
}
