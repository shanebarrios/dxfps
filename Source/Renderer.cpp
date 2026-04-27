// #include "Renderer.h"
// #include "Array.h"
// #include "DX12Common.h"
// #include "DX12Utils.h"
// #include "File.h"
// #include "GraphicsDevice.h"
// #include "Memory.h"
// #include "Scene.h"
// #include "Timer.h"
// #include "Win32Common.h"
//
// namespace Graphics
// {
//
// struct ObjectPushConstants
// {
//     u32 vertexBufferIndex;
//     u32 materialIndex;
// };
//
// struct Transform
// {
//     Math::Mat4 transform;
//     Math::Mat4 texTransform;
// };
//
// struct FrameConstants
// {
//     Math::Mat4 view;
//     Math::Mat4 invView;
//     Math::Mat4 proj;
//     Math::Mat4 invProj;
//     Math::Mat4 viewProj;
//     Math::Mat4 invViewProj;
//     Math::Vec4 eyePos;
//
//     Math::Float2 renderTargetSize;
//     Math::Float2 invRenderTargetSize;
//     float nearPlane;
//     float farPlane;
//     float totalTime;
//     float deltaTime;
//
//     Math::Float4 ambientLight;
//     Array<Light, MaxLights> lights;
//     i32 numLights;
//
//     float fogStart;
//     float fogRange;
//     float pad0;
//     Math::Float3 fogColor;
//     u32 materialBufferIndex;
// };
//
// void Renderer::InitPipelines()
// {
//     const ArenaScope scope{gScratchAllocator};
//
//     const FileData vsData = FileSystem::Get().ReadBinaryEntire(
//         "Shaders\\Basic_vs.cso", gScratchAllocator);
//     const FileData psData = FileSystem::Get().ReadBinaryEntire(
//         "Shaders\\Basic_ps.cso", gScratchAllocator);
//     ASSERT(vsData.mem && psData.mem);
//
//     const GraphicsPipelineDesc desc{
//         .vertexShader = {.type = ShaderType::Vertex,
//                          .code = vsData.mem,
//                          .codeSize = vsData.size},
//         .pixelShader = {.type = ShaderType::Pixel,
//                         .code = psData.mem,
//                         .codeSize = psData.size},
//         .rasterizerDesc = {.FillMode = D3D12_FILL_MODE_SOLID,
//                            .CullMode = D3D12_CULL_MODE_NONE,
//                            .FrontCounterClockwise = FALSE,
//                            .DepthBias = 0,
//                            .DepthBiasClamp = 0.0f,
//                            .SlopeScaledDepthBias = 0.0f,
//                            .DepthClipEnable = TRUE,
//                            .MultisampleEnable = FALSE,
//                            .AntialiasedLineEnable = FALSE,
//                            .ForcedSampleCount = 0,
//                            .ConservativeRaster =
//                                D3D12_CONSERVATIVE_RASTERIZATION_MODE_OFF},
//         .blendDesc = {.AlphaToCoverageEnable = FALSE,
//                       .IndependentBlendEnable = FALSE,
//                       .RenderTarget = {{.BlendEnable = FALSE,
//                                         .LogicOpEnable = FALSE,
//                                         .SrcBlend = D3D12_BLEND_ONE,
//                                         .DestBlend = D3D12_BLEND_ZERO,
//                                         .BlendOp = D3D12_BLEND_OP_ADD,
//                                         .SrcBlendAlpha = D3D12_BLEND_ONE,
//                                         .DestBlendAlpha = D3D12_BLEND_ZERO,
//                                         .BlendOpAlpha = D3D12_BLEND_OP_ADD,
//                                         .LogicOp = D3D12_LOGIC_OP_NOOP,
//                                         .RenderTargetWriteMask =
//                                             D3D12_COLOR_WRITE_ENABLE_ALL}}},
//         .depthStencilDesc =
//             {.DepthEnable = TRUE,
//              .DepthWriteMask = D3D12_DEPTH_WRITE_MASK_ALL,
//              .DepthFunc = D3D12_COMPARISON_FUNC_LESS,
//              .StencilEnable = FALSE,
//              .StencilReadMask = D3D12_DEFAULT_STENCIL_READ_MASK,
//              .StencilWriteMask = D3D12_DEFAULT_STENCIL_WRITE_MASK,
//              .FrontFace = {.StencilFailOp = D3D12_STENCIL_OP_KEEP,
//                            .StencilDepthFailOp = D3D12_STENCIL_OP_KEEP,
//                            .StencilPassOp = D3D12_STENCIL_OP_KEEP,
//                            .StencilFunc = D3D12_COMPARISON_FUNC_ALWAYS},
//              .BackFace = {.StencilFailOp = D3D12_STENCIL_OP_KEEP,
//                           .StencilDepthFailOp = D3D12_STENCIL_OP_KEEP,
//                           .StencilPassOp = D3D12_STENCIL_OP_KEEP,
//                           .StencilFunc = D3D12_COMPARISON_FUNC_ALWAYS}},
//         .renderTargetFormats = {DX12::BackBufferFormat},
//         .numRenderTargets = 1,
//         .sampleDesc = {.Count = 1, .Quality = 0},
//         .topology = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE};
//
//     mOpaquePipeline = gGraphicsDevice.CreateGraphicsPipeline(desc);
//
//     GraphicsPipelineDesc transparentDesc = desc;
//     transparentDesc.blendDesc = {
//         .AlphaToCoverageEnable = TRUE,
//         .IndependentBlendEnable = FALSE,
//         .RenderTarget = {D3D12_RENDER_TARGET_BLEND_DESC{
//             .BlendEnable = TRUE,
//             .LogicOpEnable = FALSE,
//             .SrcBlend = D3D12_BLEND_SRC_ALPHA,
//             .DestBlend = D3D12_BLEND_INV_SRC_ALPHA,
//             .BlendOp = D3D12_BLEND_OP_ADD,
//             .SrcBlendAlpha = D3D12_BLEND_ONE,
//             .DestBlendAlpha = D3D12_BLEND_ZERO,
//             .BlendOpAlpha = D3D12_BLEND_OP_ADD,
//             .LogicOp = D3D12_LOGIC_OP_NOOP,
//             .RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_ALL}}};
//
//     mTransparentPipeline =
//         gGraphicsDevice.CreateGraphicsPipeline(transparentDesc);
// }
//
// void Renderer::Init()
// {
//     gGraphicsDevice.Init();
//
//     InitPipelines();
//
//     for (GPUBuffer*& buf : mFrameConstantBuffers)
//     {
//         buf = gGraphicsDevice.CreateBuffer({.size = TempBufferSize,
//                                             .stride = 0,
//                                             .viewFlags = BufferView_None,
//                                             .access = BufferAccess::Upload});
//     }
//
//     const TextureDesc desc{
//         .resourceDesc = {.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D,
//                          .Alignment = 0,
//                          .Width = gGraphicsDevice.GetDisplayWidth(),
//                          .Height = gGraphicsDevice.GetDisplayHeight(),
//                          .DepthOrArraySize = 1,
//                          .MipLevels = 1,
//                          .Format = DXGI_FORMAT_D24_UNORM_S8_UINT,
//                          .SampleDesc = {.Count = 1, .Quality = 0},
//                          .Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN,
//                          .Flags = D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL},
//         .viewFlags = TextureView_Dsv};
//     mDepthBuffer = gGraphicsDevice.CreateTexture(desc, nullptr);
//
//     const BufferDesc materialDesc{.size = sizeof(Material) * 256,
//                                   .stride = sizeof(Material),
//                                   .viewFlags = BufferView_Srv,
//                                   .access = BufferAccess::Upload};
//
//     mMaterialBuffer = gGraphicsDevice.CreateBuffer(materialDesc);
//
//     mGraphicsContext = gGraphicsDevice.CreateGraphicsContext();
// }
//
// void Renderer::Shutdown()
// {
//     gGraphicsDevice.WaitIdle();
//     gGraphicsDevice.DestroyPipeline(mOpaquePipeline);
//     gGraphicsDevice.DestroyPipeline(mTransparentPipeline);
//
//     for (GPUBuffer* buf : mFrameConstantBuffers)
//     {
//         gGraphicsDevice.DestroyBuffer(buf);
//     }
//
//     for (ID3D12CommandAllocator* alloc : mGraphicsContext->cmdAllocators)
//     {
//         alloc->Release();
//     }
//
//     gGraphicsDevice.DestroyContext(mGraphicsContext);
//     gGraphicsDevice.DestroyTexture(mDepthBuffer);
//     gGraphicsDevice.DestroyBuffer(mMaterialBuffer);
//     gGraphicsDevice.Shutdown();
// }
//
// void Renderer::FinishUploads()
// {
//     gGraphicsDevice.GetUploadBuffer().Flush();
// }
//
// MaterialHandle Renderer::AllocStaticMaterial(const Material& material)
// {
//     ASSERT(mNumMaterials < 256);
//     const usize index = mNumMaterials;
//     std::memcpy(mMaterialBuffer->mapped + index * sizeof(Material),
//     &material,
//                 sizeof(Material));
//     mNumMaterials++;
//     return index;
// }
//
// Mesh Renderer::CreateMesh(Span<const Vertex> vertices, Span<const u16>
// indices)
// {
//     const usize vertexSize = vertices.Size() * sizeof(Vertex);
//     const usize indexSize = indices.Size() * sizeof(u16);
//
//     Graphics::GPUBuffer* vertexBuffer =
//         gGraphicsDevice.CreateBuffer({.size = vertexSize,
//                                       .stride = sizeof(Vertex),
//                                       .viewFlags = BufferView_Srv,
//                                       .access = BufferAccess::GPULocal});
//
//     Graphics::GPUBuffer* indexBuffer =
//         gGraphicsDevice.CreateBuffer({.size = vertexSize,
//                                       .stride = sizeof(u16),
//                                       .viewFlags = BufferView_None,
//                                       .access = BufferAccess::GPULocal});
//
//     const UploadContext ctx =
//         gGraphicsDevice.GetUploadBuffer().ResourceUploadBegin(
//             vertexSize + indexSize, 0);
//     std::memcpy(ctx.mapped, vertices.Data(), vertexSize);
//     std::memcpy(ctx.mapped + vertexSize, indices.Data(), indexSize);
//     ctx.cmdList->CopyBufferRegion(vertexBuffer->resource, 0, ctx.buffer,
//                                   ctx.bufferOffset, vertexSize);
//     ctx.cmdList->CopyBufferRegion(indexBuffer->resource, 0, ctx.buffer,
//                                   ctx.bufferOffset + vertexSize, indexSize);
//     gGraphicsDevice.GetUploadBuffer().ResourceUploadSubmit(ctx);
//
//     return Mesh{.vertexBuffer = vertexBuffer,
//                 .indexBuffer = indexBuffer,
//                 .indexCount = static_cast<u32>(indices.Size())};
// }
//
// void Renderer::BeginFrame(const Scene& scene, const Timer& gameTimer)
// {
//     gGraphicsDevice.BeginFrame();
//     mConstantBufferOffset = 0;
//
//     mGraphicsContext->Reset();
//
//     Texture* backbuffer = gGraphicsDevice.GetBackbuffer();
//
//     mGraphicsContext->InsertBarrier(backbuffer,
//                                     D3D12_RESOURCE_STATE_RENDER_TARGET);
//     const Viewport viewport{
//         .rect = {0.0f, 0.0f,
//                  static_cast<float>(gGraphicsDevice.GetDisplayWidth()),
//                  static_cast<float>(gGraphicsDevice.GetDisplayHeight())},
//         .minDepth = 0.0f,
//         .maxDepth = 1.0f};
//     mGraphicsContext->SetViewports({&viewport, 1});
//
//     const Math::RectInt scissors{
//         .x = 0,
//         .y = 0,
//         .width = static_cast<int>(gGraphicsDevice.GetDisplayWidth()),
//         .height = static_cast<int>(gGraphicsDevice.GetDisplayHeight())};
//     mGraphicsContext->SetScissorRects({&scissors, 1});
//
//     const Math::Float3 fogColor = scene.GetFog().color;
//     mGraphicsContext->ClearRenderTarget(
//         backbuffer,
//         RGBA32F{.r = fogColor.x, .g = fogColor.y, .b = fogColor.z, .a
//         = 1.0f});
//     mGraphicsContext->ClearDepthStencil(mDepthBuffer, 1.0f, 0);
//
//     mGraphicsContext->SetRenderTargets({&backbuffer, 1}, mDepthBuffer);
//     mGraphicsContext->SetPipeline(mTransparentPipeline);
//     mGraphicsContext->SetTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
//
//     const Camera& camera = scene.GetCamera();
//
//     const auto view = camera.GetWorldToView();
//     const auto invView = Math::RTInverse(view);
//     const auto proj = camera.GetViewToProj();
//     const auto invProj = Math::InverseProjection(proj);
//     const auto viewProj = camera.GetWorldToProj();
//     const auto lights = scene.GetLights();
//     const Fog& fog = scene.GetFog();
//
//     FrameConstants constants;
//     constants.view = view;
//     constants.invView = invView;
//     constants.proj = proj;
//     constants.invProj = invProj;
//     constants.viewProj = viewProj;
//     constants.invViewProj = Math::Mult(invProj, invView);
//     constants.eyePos = camera.GetPos();
//     constants.renderTargetSize = {
//         static_cast<float>(gGraphicsDevice.GetDisplayWidth()),
//         static_cast<float>(gGraphicsDevice.GetDisplayHeight())};
//     constants.invRenderTargetSize =
//         {static_cast<float>(1.0f / gGraphicsDevice.GetDisplayWidth()),
//          static_cast<float>(1.0f / gGraphicsDevice.GetDisplayHeight())},
//     constants.nearPlane = camera.GetNearPlane(),
//     constants.farPlane = camera.GetFarPlane(),
//     constants.totalTime = gameTimer.GetTotalTime(),
//     constants.deltaTime = gameTimer.GetDeltaTime(),
//     constants.ambientLight = scene.GetAmbientLight(), constants.lights = {},
//     constants.numLights = static_cast<i32>(lights.Size()),
//     constants.fogStart = fog.start, constants.fogRange = fog.range,
//     constants.fogColor = fog.color;
//     constants.materialBufferIndex = mMaterialBuffer->srvDescriptor.index;
//
//     std::memcpy(&constants.lights, scene.GetLights().Data(),
//                 Math::Min(lights.Size(), MaxLights) * sizeof(Light));
//
//     std::memcpy(mFrameConstantBuffers[gGraphicsDevice.GetFrameIndex()]->mapped,
//                 &constants, sizeof(FrameConstants));
//
//     mGraphicsContext->SetConstantBuffer(
//         2, mFrameConstantBuffers[gGraphicsDevice.GetFrameIndex()],
//         mConstantBufferOffset);
//     mConstantBufferOffset += AlignUp<usize>(sizeof(constants), 256);
// } // namespace DX12
//
// void Renderer::Draw(Span<const Renderable> objects)
// {
//     for (usize i = 0; i < objects.Size(); i++)
//     {
//         const Renderable& object = objects[i];
//         const ObjectPushConstants objConstants = {
//             .vertexBufferIndex =
//             object.mesh.vertexBuffer->srvDescriptor.index, .materialIndex =
//             static_cast<u32>(object.material)};
//
//         mGraphicsContext->SetIndexBuffer(object.mesh.indexBuffer);
//         mGraphicsContext->SetPushConstants(0, &objConstants,
//                                            sizeof(objConstants), 0);
//
//         const Transform transform{.transform = object.transform,
//                                   .texTransform = Math::Mat4::Identity()};
//         std::memcpy(
//             mFrameConstantBuffers[gGraphicsDevice.GetFrameIndex()]->mapped +
//                 mConstantBufferOffset,
//             &transform, sizeof(Transform));
//
//         mGraphicsContext->SetConstantBuffer(
//             1, mFrameConstantBuffers[gGraphicsDevice.GetFrameIndex()],
//             mConstantBufferOffset);
//         mConstantBufferOffset += 256;
//
//         mGraphicsContext->DrawIndexedInstanced(object.mesh.indexCount, 1, 0,
//         0,
//                                                0);
//     }
// }
//
// void Renderer::EndFrame()
// {
//     mGraphicsContext->InsertBarrier(gGraphicsDevice.GetBackbuffer(),
//                                     D3D12_RESOURCE_STATE_PRESENT);
//     gGraphicsDevice.SubmitContext(mGraphicsContext);
//     gGraphicsDevice.EndFrame();
//     gGraphicsDevice.Present();
// }
//
// void Renderer::Render(const Scene& scene, const Timer& gameTimer)
// {
//     BeginFrame(scene, gameTimer);
//
//     Draw(scene.GetObjects());
//     EndFrame();
// }
// } // namespace Graphics
