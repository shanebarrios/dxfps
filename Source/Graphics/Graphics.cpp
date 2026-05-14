#include "Graphics/Graphics.h"
#include "Graphics/DX12Utils.h"
#include "Graphics/GraphicsDevice.h"
#include "Lib/Assert.h"

namespace Graphics
{
void Context::Shutdown()
{
    cmdList->Release();
    for (ID3D12CommandAllocator* alloc : cmdAllocators)
    {
        alloc->Release();
    }
}

void Context::Reset()
{
    const usize frameIndex = gGraphicsDevice.GetFrameIndex();
    cmdAllocators[frameIndex]->Reset();
    cmdList->Reset(cmdAllocators[frameIndex], nullptr);
    ID3D12DescriptorHeap* heaps[] = {
        gGraphicsDevice.GetPassDescriptorHeap().GetNativeHeap()};
    cmdList->SetDescriptorHeaps(1, heaps);
    if (type == ContextType::Graphics)
        cmdList->SetGraphicsRootSignature(
            gGraphicsDevice.GetDefaultRootSignature());
    else
        cmdList->SetComputeRootSignature(
            gGraphicsDevice.GetDefaultRootSignature());
}

void Context::CopyResource(const GPUResource* dst, const GPUResource* src)
{
    cmdList->CopyResource(dst->resource, src->resource);
}

void Context::InsertBarrier(GPUResource* resource,
                            D3D12_RESOURCE_STATES newState)
{
    if (newState == resource->state)
        return;

    if (pendingBarriers.Size() == pendingBarriers.Capacity())
        FlushBarriers();

    const D3D12_RESOURCE_BARRIER barrier = DX12::Utils::ResourceBarrier(
        resource->resource, resource->state, newState);

    pendingBarriers.Append(barrier);
    resource->state = newState;
}

void Context::FlushBarriers()
{
    cmdList->ResourceBarrier(pendingBarriers.Size(), pendingBarriers.Data());
    pendingBarriers.Clear();
}

void GraphicsContext::SetViewports(Span<const Viewport> viewports)
{
    StaticArr<D3D12_VIEWPORT,
              D3D12_VIEWPORT_AND_SCISSORRECT_OBJECT_COUNT_PER_PIPELINE>
        nativeViewports;
    ASSERT(viewports.Size() <= nativeViewports.Capacity());

    for (const Viewport& viewport : viewports)
    {
        nativeViewports.Append({.TopLeftX = viewport.rect.x,
                                .TopLeftY = viewport.rect.y,
                                .Width = viewport.rect.width,
                                .Height = viewport.rect.height,
                                .MinDepth = viewport.minDepth,
                                .MaxDepth = viewport.maxDepth});
    }

    cmdList->RSSetViewports(static_cast<UINT>(nativeViewports.Size()),
                            nativeViewports.Data());
}

void GraphicsContext::SetScissorRects(Span<const RectInt> rects)
{
    StaticArr<tagRECT, 16> nativeRects;
    ASSERT(rects.Size() <= nativeRects.Capacity());
    for (const RectInt& rect : rects)
    {
        nativeRects.Append({.left = rect.x,
                            .top = rect.y,
                            .right = rect.x + rect.width,
                            .bottom = rect.y + rect.height});
    }

    cmdList->RSSetScissorRects(static_cast<UINT>(nativeRects.Size()),
                               nativeRects.Data());
}

void GraphicsContext::SetRenderTargets(Span<Texture* const> targets,
                                       const Texture* depthStencil)
{
    StaticArr<D3D12_CPU_DESCRIPTOR_HANDLE,
              D3D12_SIMULTANEOUS_RENDER_TARGET_COUNT>
        targetDescriptors;
    ASSERT(targets.Size() < targetDescriptors.Capacity());

    for (const Texture* tex : targets)
    {
        ASSERT(tex->rtvDescriptor.handleCpu.ptr);
        targetDescriptors.Append(tex->rtvDescriptor.handleCpu);
    }

    cmdList->OMSetRenderTargets(
        static_cast<UINT>(targetDescriptors.Size()), targetDescriptors.Data(),
        FALSE, depthStencil ? &depthStencil->dsvDescriptor.handleCpu : nullptr);
}

void GraphicsContext::SetPipeline(const Pipeline* pipeline)
{
    cmdList->SetPipelineState(pipeline->pipeline);
}

void GraphicsContext::SetTopology(D3D_PRIMITIVE_TOPOLOGY topology)
{
    cmdList->IASetPrimitiveTopology(topology);
}

void GraphicsContext::SetIndexBuffer(const GPUBuffer* buffer)
{
    const D3D12_INDEX_BUFFER_VIEW view{
        .BufferLocation = buffer->gpuAddress,
        .SizeInBytes = static_cast<UINT>(buffer->resourceSize),
        .Format = DXGI_FORMAT_R16_UINT};
    cmdList->IASetIndexBuffer(&view);
}

void GraphicsContext::SetConstantBuffer(u32 slot, const GPUBuffer* buf,
                                        usize offset)
{
    cmdList->SetGraphicsRootConstantBufferView(slot, buf->gpuAddress + offset);
}

void GraphicsContext::SetPushConstants(u32 slot, const void* data, usize size,
                                       usize offset)
{
    ASSERT(size % 4 == 0);
    cmdList->SetGraphicsRoot32BitConstants(static_cast<UINT>(slot),
                                           static_cast<UINT>(size / 4), data,
                                           static_cast<UINT>(offset / 4));
}

void GraphicsContext::ClearRenderTarget(const Texture* tex,
                                        const RGBA32F& color)
{
    ASSERT(tex->rtvDescriptor.handleCpu.ptr);
    const FLOAT nativeColor[]{color.r, color.g, color.b, color.a};
    cmdList->ClearRenderTargetView(tex->rtvDescriptor.handleCpu, nativeColor, 0,
                                   nullptr);
}

void GraphicsContext::ClearDepthStencil(const Texture* tex, float depth,
                                        u8 stencil)
{
    ASSERT(tex->dsvDescriptor.handleCpu.ptr);
    cmdList->ClearDepthStencilView(tex->dsvDescriptor.handleCpu,
                                   D3D12_CLEAR_FLAG_DEPTH |
                                       D3D12_CLEAR_FLAG_STENCIL,
                                   depth, stencil, 0, nullptr);
}

void GraphicsContext::DrawIndexedInstanced(usize indexCount,
                                           usize instanceCount,
                                           usize startIndex, usize startVertex,
                                           usize startInstance)
{
    cmdList->DrawIndexedInstanced(
        static_cast<UINT>(indexCount), static_cast<UINT>(instanceCount),
        static_cast<UINT>(startIndex), static_cast<UINT>(startVertex),
        static_cast<UINT>(startInstance));
}

void GraphicsContext::DrawInstanced(usize vertexCount, usize instanceCount,
                                    usize startVertex, usize startInstance)
{
    cmdList->DrawInstanced(
        static_cast<UINT>(vertexCount), static_cast<UINT>(instanceCount),
        static_cast<UINT>(startVertex), static_cast<UINT>(startInstance));
}

void GraphicsContext::ResolveImage(const Texture* src, const Texture* dst)
{
    cmdList->ResolveSubresource(dst->resource, 0, src->resource, 0,
                                src->desc.Format);
}

void ComputeContext::SetPipeline(const Pipeline* pipeline)
{
    ASSERT(pipeline->type == PipelineType::Compute);
    cmdList->SetPipelineState(pipeline->pipeline);
}

void ComputeContext::Dispatch(u32 groupCountX, u32 groupCountY, u32 groupCountZ)
{
    cmdList->Dispatch(groupCountX, groupCountY, groupCountZ);
}

void ComputeContext::SetPushConstants(u32 slot, const void* data, usize size,
                                      usize offset)
{
    ASSERT(size % 4 == 0);
    cmdList->SetComputeRoot32BitConstants(static_cast<UINT>(slot),
                                          static_cast<UINT>(size / 4), data,
                                          static_cast<UINT>(offset / 4));
}

} // namespace Graphics
