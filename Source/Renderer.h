// #pragma once
//
// #include "Graphics.h"
// #include "RenderCommon.h"
// #include "Span.h"
//
// class Window;
// class Scene;
//
// struct Renderable;
// struct ID3D12RootSignature;
// class Camera;
// class Timer;
//
// namespace Graphics
// {
// class Renderer
// {
//   public:
//     static Renderer& Get()
//     {
//         extern Renderer gRenderSystem;
//         return gRenderSystem;
//     }
//
//     void Init();
//
//     void Shutdown();
//
//     void Render(const Scene& scene, const Timer& gameTimer);
//
//     MaterialHandle AllocStaticMaterial(const Material& material);
//
//     Mesh CreateMesh(Span<const Vertex> vertices, Span<const u16> indices);
//
//     void FinishUploads();
//
//   private:
//     void InitPipelines();
//
//     void BindConstantBuffer(const void* data, usize size, u32 slot);
//
//     template <typename T> void BindConstantBuffer(const T& data, u32 slot)
//     {
//         BindConstantBuffer(&data, sizeof(T), slot);
//     }
//
//     void BeginFrame(const Scene& scene, const Timer& gameTimer);
//
//     void Draw(Span<const Renderable> objects);
//
//     void EndFrame();
//
//   private:
//     Array<GPUBuffer*, FramesInFlight> mFrameConstantBuffers;
//     usize mConstantBufferOffset;
//
//     GraphicsContext* mGraphicsContext;
//     Pipeline* mOpaquePipeline;
//     Pipeline* mTransparentPipeline;
//     Texture* mDepthBuffer;
//     GPUBuffer* mMaterialBuffer;
//
//     usize mNumMaterials;
// };
// } // namespace Graphics
//
// inline Graphics::Renderer gRenderSystem;
