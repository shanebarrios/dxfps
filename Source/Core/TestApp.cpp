#include "Core/TestApp.h"
#include "Core/File.h"
#include "Core/Input.h"
#include "Graphics/GeometryBuilder.h"
#include "Graphics/GraphicsDevice.h"
#include "Graphics/Texture.h"
#include "Lib/Timer.h"
#include "Tools/ObjLoader.h"

using namespace Graphics;

static constexpr usize MaxMaterials = 256;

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

    const BufferDesc materialDesc{.size = sizeof(ShaderMaterial) * MaxMaterials,
                                  .stride = sizeof(ShaderMaterial),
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
    gGraphicsDevice.DestroyPipeline(mMarkStencilPipeline);
    gGraphicsDevice.DestroyPipeline(mTransparentPipeline);
    gGraphicsDevice.DestroyPipeline(mDrawReflectionsPipeline);
    gGraphicsDevice.DestroyPipeline(mShadowPipeline);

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
        gGraphicsDevice.DestroyBuffer(mesh->buffers.vertex);
        gGraphicsDevice.DestroyBuffer(mesh->buffers.index);
        delete mesh;
    }

    gGraphicsDevice.Shutdown();
}
void TestApp::InitScene()
{
    Optional<Obj::Model> model = Obj::Load("Models/Gamepad/Gamepad.obj");

    ASSERT(model);
    mMeshes["gamepad"_sid] = CreateMesh(*model);

    Graphics::Texture* tex1 = LoadTextureFromDDS("checkboard.dds");
    Graphics::Texture* tex2 = LoadTextureFromDDS("bricks.dds");
    Graphics::Texture* tex3 = LoadTextureFromDDS("ice.dds");
    mTextures["checkerboard"_sid] = tex1;
    mTextures["bricks"_sid] = tex2;
    mTextures["ice"_sid] = tex3;

    Material& floorMat = CreateMaterial("floor"_sid);
    floorMat.ambientMap = tex1;
    floorMat.diffuseMap = tex1;
    floorMat.specularMap = tex1;

    Material& wallMat = CreateMaterial("wall"_sid);
    wallMat.ambientMap = tex2;
    wallMat.diffuseMap = tex2;
    wallMat.specularMap = tex2;

    Material& mirrorMat = CreateMaterial("mirror"_sid);
    mirrorMat.ambientMap = tex3;
    mirrorMat.diffuseMap = tex3;
    mirrorMat.specularMap = tex3;
    mirrorMat.dissolve = 0.3f;
    mirrorMat.passType = PassType::Mirror;

    Material& shadowMat = CreateMaterial("shadow"_sid);
    shadowMat.ambient = {};
    shadowMat.diffuse = {};
    shadowMat.specular = {};
    shadowMat.dissolve = 0.5f;

    static constexpr Array<Vertex, 20> vertices = {
        // Floor: Observe we tile texture coordinates.
        Vertex{{-3.5f, 0.0f, -10.0f}, 0.0f, {0.0f, 1.0f, 0.0f}, 4.0f}, // 0
        Vertex{{-3.5f, 0.0f, 0.0f}, 0.0f, {0.0f, 1.0f, 0.0f}, 0.0f},
        Vertex{{7.5f, 0.0f, 0.0f}, 4.0f, {0.0f, 1.0f, 0.0f}, 0.0f},
        Vertex{{7.5f, 0.0f, -10.0f}, 4.0f, {0.0f, 1.0f, 0.0f}, 4.0f},

        // Wall: Observe we tile texture coordinates, and that we
        // leave a gap in the middle for the mirror.
        Vertex{{-3.5f, 0.0f, 0.0f}, 0.0f, {0.0f, 0.0f, -1.0f}, 2.0f}, // 4
        Vertex{{-3.5f, 4.0f, 0.0f}, 0.0f, {0.0f, 0.0f, -1.0f}, 0.0f},
        Vertex{{-2.5f, 4.0f, 0.0f}, 0.5f, {0.0f, 0.0f, -1.0f}, 0.0f},
        Vertex{{-2.5f, 0.0f, 0.0f}, 0.5f, {0.0f, 0.0f, -1.0f}, 2.0f},

        Vertex{{2.5f, 0.0f, 0.0f}, 0.0f, {0.0f, 0.0f, -1.0f}, 2.0f}, // 8
        Vertex{{2.5f, 4.0f, 0.0f}, 0.0f, {0.0f, 0.0f, -1.0f}, 0.0f},
        Vertex{{7.5f, 4.0f, 0.0f}, 2.0f, {0.0f, 0.0f, -1.0f}, 0.0f},
        Vertex{{7.5f, 0.0f, 0.0f}, 2.0f, {0.0f, 0.0f, -1.0f}, 2.0f},

        Vertex{{-3.5f, 4.0f, 0.0f}, 0.0f, {0.0f, 0.0f, -1.0f}, 1.0f}, // 12
        Vertex{{-3.5f, 6.0f, 0.0f}, 0.0f, {0.0f, 0.0f, -1.0f}, 0.0f},
        Vertex{{7.5f, 6.0f, 0.0f}, 6.0f, {0.0f, 0.0f, -1.0f}, 0.0f},
        Vertex{{7.5f, 4.0f, 0.0f}, 6.0f, {0.0f, 0.0f, -1.0f}, 1.0f},

        // Mirror
        Vertex{{-2.5f, 0.0f, 0.0f}, 0.0f, {0.0f, 0.0f, -1.0f}, 1.0f}, // 16
        Vertex{{-2.5f, 4.0f, 0.0f}, 0.0f, {0.0f, 0.0f, -1.0f}, 0.0f},
        Vertex{{2.5f, 4.0f, 0.0f}, 1.0f, {0.0f, 0.0f, -1.0f}, 0.0f},
        Vertex{{2.5f, 0.0f, 0.0f}, 1.0f, {0.0f, 0.0f, -1.0f}, 1.0f}};

    static constexpr Array<u16, 30> indices = {// Floor
                                               0, 1, 2, 0, 2, 3,
                                               // Walls
                                               4, 5, 6, 4, 6, 7, 8, 9, 10, 8,
                                               10, 11, 12, 13, 14, 12, 14, 15,
                                               // Mirror
                                               16, 17, 18, 16, 18, 19};

    Mesh* roomMesh = new Mesh{};
    roomMesh->buffers = UploadMeshData(vertices, indices);
    roomMesh->submeshes.Append({0, 6, mMaterialMap["floor"_sid]});
    roomMesh->submeshes.Append({6, 18, mMaterialMap["wall"_sid]});
    roomMesh->submeshes.Append({24, 6, mMaterialMap["mirror"_sid]});
    mMeshes["room"_sid] = roomMesh;

    UploadMaterials();
    gGraphicsDevice.GetUploadBuffer().Flush();

    const auto dir = Math::Normalized({0.0f, -0.8f, 0.1f});

    mLights.Append(Light{.type = LightType::Directional,
                         .specular = {1.0f, 1.0f, 1.0f},
                         .diffuse = {1.0f, 1.0f, 1.0f},
                         .direction = dir});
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

    mControllerTransform =
        Math::Mat4::RotateAxis({1.0f, 1.0f, 1.0f}, timer.GetTotalTime()) *
        Math::Mat4::Translate(0.0f, 1.0f, -4.0f);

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

    const RectInt scissors{
        .x = 0,
        .y = 0,
        .width = static_cast<int>(gGraphicsDevice.GetDisplayWidth()),
        .height = static_cast<int>(gGraphicsDevice.GetDisplayHeight())};
    mGraphicsContext->SetScissorRects({&scissors, 1});

    mGraphicsContext->ClearRenderTarget(
        backbuffer, RGBA32F{.r = 0.05f, .g = 0.05f, .b = 0.05f, .a = 1.0f});
    mGraphicsContext->ClearDepthStencil(mDepthBuffer, 1.0f, 0);

    mGraphicsContext->SetRenderTargets({&backbuffer, 1}, mDepthBuffer);
    mGraphicsContext->SetTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    SetFrameConstants();

    Submit(mMeshes["room"_sid]);
    Submit(mMeshes["gamepad"_sid], mControllerTransform, true);

    mGraphicsContext->SetPipeline(mOpaquePipeline);
    DrawRenderables(mDrawQueue.opaqueObjects);

    mGraphicsContext->SetPipeline(mMarkStencilPipeline);
    mGraphicsContext->cmdList->OMSetStencilRef(1);
    DrawRenderables(mDrawQueue.mirrors);

    mGraphicsContext->SetPipeline(mDrawReflectionsPipeline);
    mGraphicsContext->cmdList->OMSetStencilRef(1);
    SetFrameConstants(true);
    DrawRenderables(mDrawQueue.opaqueObjects);

    mGraphicsContext->SetPipeline(mTransparentPipeline);
    mGraphicsContext->cmdList->OMSetStencilRef(0);
    SetFrameConstants(false);
    DrawRenderables(mDrawQueue.transparentObjects);

    mGraphicsContext->SetPipeline(mShadowPipeline);
    DrawRenderables(mDrawQueue.shadowed);

    mGraphicsContext->InsertBarrier(gGraphicsDevice.GetBackbuffer(),
                                    D3D12_RESOURCE_STATE_PRESENT);
    gGraphicsDevice.SubmitContext(mGraphicsContext);
    gGraphicsDevice.EndFrame();
    gGraphicsDevice.Present();

    mDrawQueue.Clear();
}

void TestApp::UploadMaterials()
{
    ShaderMaterial* mappedMaterials =
        reinterpret_cast<ShaderMaterial*>(mMaterialBuffer->mapped);
    for (usize i = 0; i < mMaterials.Size(); i++)
    {
        Material& mat = mMaterials[i];
        if (mat.dirty)
        {
            ShaderMaterial& shaderMat = mappedMaterials[i];
            shaderMat.ambient = mat.ambient;
            shaderMat.specular = mat.specular;
            shaderMat.diffuse = mat.diffuse;
            shaderMat.shininess = mat.shininess;
            shaderMat.dissolve = mat.dissolve;
            shaderMat.ambientMap = mat.ambientMap
                                       ? mat.ambientMap->srvDescriptor.index
                                       : INVALID_TEX_INDEX;
            shaderMat.specularMap = mat.specularMap
                                        ? mat.specularMap->srvDescriptor.index
                                        : INVALID_TEX_INDEX;
            shaderMat.diffuseMap = mat.diffuseMap
                                       ? mat.diffuseMap->srvDescriptor.index
                                       : INVALID_TEX_INDEX;
            shaderMat.shininessMap = mat.shininessMap
                                         ? mat.shininessMap->srvDescriptor.index
                                         : INVALID_TEX_INDEX;
            shaderMat.uvScale = {1.0f, 1.0f};
            mat.dirty = false;
        }
    }
}

void TestApp::Submit(Mesh* mesh, const Math::Mat4& transform, bool shadow)
{
    Math::Mat4 shadowTransform;
    if (shadow)
    {
        const Math::Vec4 shadowPlane{0.0f, 1.0f, 0.0f, 0.0f};
        const Math::Dir3 toLight = -Math::Dir3{mLights[0].direction};

        shadowTransform = Math::Mat4::Shadow(shadowPlane, toLight) *
                          Math::Mat4::Translate(0.0f, 0.001f, 0.0f);
    }

    for (Submesh& submesh : mesh->submeshes)
    {
        Material& mat = mMaterials[submesh.material];
        const Renderable renderable{.vertexBuffer = mesh->buffers.vertex,
                                    .indexBuffer = mesh->buffers.index,
                                    .material = submesh.material,
                                    .transform = transform,
                                    .indexBegin = submesh.indexBegin,
                                    .indexCount = submesh.indexCount};
        if (shadow)
        {
            const Renderable shadowed{.vertexBuffer = mesh->buffers.vertex,
                                      .indexBuffer = mesh->buffers.index,
                                      .material = mMaterialMap["shadow"_sid],
                                      .transform = transform * shadowTransform,
                                      .indexBegin = submesh.indexBegin,
                                      .indexCount = submesh.indexCount};
            mDrawQueue.shadowed.Append(shadowed);
        }
        if (mat.passType == PassType::Opaque)
        {
            mDrawQueue.opaqueObjects.Append(renderable);
        }
        else if (mat.passType == PassType::Transparent)
        {
            mDrawQueue.transparentObjects.Append(renderable);
        }
        else if (mat.passType == PassType::Mirror)
        {
            mDrawQueue.mirrors.Append(renderable);
            mDrawQueue.transparentObjects.Append(renderable);
        }
    }
}

void TestApp::DrawRenderables(Span<const Renderable> renderables)
{
    for (const Renderable& renderable : renderables)
    {
        mGraphicsContext->SetIndexBuffer(renderable.indexBuffer);
        const ObjectPushConstants objConstants{
            .transform = renderable.transform,
            .vertexBufferIndex = renderable.vertexBuffer->srvDescriptor.index,
            .materialIndex = static_cast<u32>(renderable.material)};
        mGraphicsContext->SetPushConstants(0, &objConstants,
                                           sizeof(objConstants), 0);
        mGraphicsContext->DrawIndexedInstanced(renderable.indexCount, 1,
                                               renderable.indexBegin, 0, 0);
    }
}

void TestApp::SetFrameConstants(bool mirrored)
{
    auto view = mCamera.GetWorldToView();
    auto reflect = Math::Mat4::Reflect({0.0f, 0.0f, 1.0f});
    if (mirrored)
    {
        view = reflect * view;
    }
    const auto invView = Math::RTInverse(view);
    const auto proj = mCamera.GetViewToProj();
    const auto invProj = Math::InverseProjection(proj);
    const auto viewProj = view * proj;
    const Float3 cameraPos =
        mirrored ? Math::Mult(mCamera.GetPos(), reflect) : mCamera.GetPos();

    FrameConstants constants{};
    constants.view = view;
    constants.invView = invView;
    constants.proj = proj;
    constants.invProj = invProj;
    constants.viewProj = viewProj;
    constants.invViewProj = Math::Mult(invProj, invView);
    constants.eyePos = {cameraPos.x, cameraPos.y, cameraPos.z, 1.0f};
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

    std::memcpy(mFrameConstantBuffers[gGraphicsDevice.GetFrameIndex()]->mapped +
                    mConstantBufferOffset,
                &constants, sizeof(FrameConstants));

    mGraphicsContext->SetConstantBuffer(
        1, mFrameConstantBuffers[gGraphicsDevice.GetFrameIndex()],
        mConstantBufferOffset);
    mConstantBufferOffset += AlignUp<usize>(sizeof(constants), 256);
}

void TestApp::InitPipelines()
{
    const ArenaScope scope{gScratchAllocator};

    const FileData vsData =
        gFileSystem.ReadBinaryEntire("Shaders/Basic_vs.cso", gScratchAllocator);
    const FileData psData =
        gFileSystem.ReadBinaryEntire("Shaders/Basic_ps.cso", gScratchAllocator);
    ASSERT(vsData.mem && psData.mem);

    const GraphicsPipelineDesc desc{
        .vertexShader = {.type = ShaderType::Vertex,
                         .code = vsData.mem,
                         .codeSize = vsData.size},
        .pixelShader = {.type = ShaderType::Pixel,
                        .code = psData.mem,
                        .codeSize = psData.size},
        .rasterizerDesc = {.FillMode = D3D12_FILL_MODE_SOLID,
                           .CullMode = D3D12_CULL_MODE_BACK,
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

    GraphicsPipelineDesc transparentDesc = desc;
    transparentDesc.blendDesc.RenderTarget[0] = {
        .BlendEnable = TRUE,
        .LogicOpEnable = FALSE,
        .SrcBlend = D3D12_BLEND_SRC_ALPHA,
        .DestBlend = D3D12_BLEND_INV_SRC_ALPHA,
        .BlendOp = D3D12_BLEND_OP_ADD,
        .SrcBlendAlpha = D3D12_BLEND_ONE,
        .DestBlendAlpha = D3D12_BLEND_INV_SRC_ALPHA,
        .BlendOpAlpha = D3D12_BLEND_OP_ADD,
        .LogicOp = D3D12_LOGIC_OP_NOOP,
        .RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_ALL};

    mTransparentPipeline =
        gGraphicsDevice.CreateGraphicsPipeline(transparentDesc);

    GraphicsPipelineDesc markStencilDesc = desc;
    markStencilDesc.blendDesc.RenderTarget[0].RenderTargetWriteMask = 0;
    markStencilDesc.depthStencilDesc.DepthWriteMask =
        D3D12_DEPTH_WRITE_MASK_ZERO;
    markStencilDesc.depthStencilDesc.StencilEnable = TRUE;
    markStencilDesc.depthStencilDesc.FrontFace = {
        .StencilFailOp = D3D12_STENCIL_OP_KEEP,
        .StencilDepthFailOp = D3D12_STENCIL_OP_KEEP,
        .StencilPassOp = D3D12_STENCIL_OP_REPLACE,
        .StencilFunc = D3D12_COMPARISON_FUNC_ALWAYS};
    markStencilDesc.depthStencilDesc.BackFace =
        markStencilDesc.depthStencilDesc.FrontFace;

    mMarkStencilPipeline =
        gGraphicsDevice.CreateGraphicsPipeline(markStencilDesc);

    GraphicsPipelineDesc drawReflectionsDesc = desc;
    drawReflectionsDesc.rasterizerDesc.CullMode = D3D12_CULL_MODE_FRONT;
    drawReflectionsDesc.depthStencilDesc.StencilEnable = TRUE;
    drawReflectionsDesc.depthStencilDesc.FrontFace = {
        .StencilFailOp = D3D12_STENCIL_OP_KEEP,
        .StencilDepthFailOp = D3D12_STENCIL_OP_KEEP,
        .StencilPassOp = D3D12_STENCIL_OP_KEEP,
        .StencilFunc = D3D12_COMPARISON_FUNC_EQUAL};
    drawReflectionsDesc.depthStencilDesc.BackFace =
        drawReflectionsDesc.depthStencilDesc.FrontFace;

    mDrawReflectionsPipeline =
        gGraphicsDevice.CreateGraphicsPipeline(drawReflectionsDesc);

    GraphicsPipelineDesc shadowDesc = transparentDesc;
    shadowDesc.depthStencilDesc.StencilEnable = TRUE;
    shadowDesc.depthStencilDesc.FrontFace = {
        .StencilFailOp = D3D12_STENCIL_OP_KEEP,
        .StencilDepthFailOp = D3D12_STENCIL_OP_KEEP,
        .StencilPassOp = D3D12_STENCIL_OP_INCR,
        .StencilFunc = D3D12_COMPARISON_FUNC_EQUAL};

    mShadowPipeline = gGraphicsDevice.CreateGraphicsPipeline(shadowDesc);
}

Mesh* TestApp::CreateMesh(const Obj::Model& model)
{
    const usize materialAdd = mMaterials.Size();
    for (const Obj::Material& objMat : model.materials)
    {
        Material& mat = CreateMaterial(objMat.name);
        mat.ambient = objMat.ambient;
        mat.diffuse = objMat.diffuse;
        mat.specular = objMat.specular;
        mat.shininess = objMat.shininess;
        mat.dissolve = objMat.dissolve;
        mat.ambientMap = nullptr;
        mat.specularMap = nullptr;
        mat.diffuseMap = nullptr;
        mat.shininessMap = nullptr;
    }

    DynArray<Submesh> submeshes(model.submeshes.Size());
    for (usize i = 0; i < submeshes.Size(); i++)
    {
        submeshes[i].indexBegin = model.submeshes[i].indexBegin;
        submeshes[i].indexCount = model.submeshes[i].indexCount;
        submeshes[i].material = model.submeshes[i].materialIndex + materialAdd;
    }

    return new Mesh{.buffers = UploadMeshData(model.vertices, model.indices),
                    .submeshes = Move(submeshes)};
}

Material& TestApp::CreateMaterial(StringID name)
{
    if (auto it = mMaterialMap.Find(name); it != mMaterialMap.end())
        return mMaterials[it->second];
    mMaterialMap.Insert(name, mMaterials.Size());
    mMaterials.Append({});
    Material& mat = mMaterials.Back();
    mat.InitDefault();
    return mat;
}

MeshBuffers TestApp::UploadMeshData(Span<const Vertex> vertices,
                                    Span<const u16> indices)
{
    const usize vertexSize = vertices.Size() * sizeof(Vertex);
    const usize indexSize = indices.Size() * sizeof(u16);

    GPUBuffer* vertexBuffer =
        gGraphicsDevice.CreateBuffer({.size = vertexSize,
                                      .stride = sizeof(Vertex),
                                      .viewFlags = BufferView_Srv,
                                      .access = BufferAccess::GPULocal});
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

    return {vertexBuffer, indexBuffer};
}
