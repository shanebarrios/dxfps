#include "DebugUI.h"
#include "Core/Window.h"
#include "Graphics/GraphicsDevice.h"
#include "Platform/Win32/Win32Common.h"
#include "imgui.h"
#include "imgui_impl_dx12.h"
#include "imgui_impl_win32.h"

namespace Graphics
{
void DebugUI::Init()
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    ImGui_ImplDX12_InitInfo initInfo{};
    Device& device = gGraphicsDevice;

    initInfo.Device = device.GetNativeDevice();
    initInfo.CommandQueue =
        device.GetQueue(Graphics::QueueType::Graphics).queue;
    initInfo.NumFramesInFlight = FramesInFlight;
    initInfo.RTVFormat = DX12::BackBufferFormat;
    initInfo.SrvDescriptorHeap = device.GetPassDescriptorHeap().GetNativeHeap();
    initInfo.SrvDescriptorAllocFn =
        [](ImGui_ImplDX12_InitInfo* info,
           D3D12_CPU_DESCRIPTOR_HANDLE* outCpuHandle,
           D3D12_GPU_DESCRIPTOR_HANDLE* outGpuHandle) {
            gGraphicsDevice.ImGuiAllocSrv(info, outCpuHandle, outGpuHandle);
        };
    initInfo.SrvDescriptorFreeFn = [](ImGui_ImplDX12_InitInfo* info,
                                      D3D12_CPU_DESCRIPTOR_HANDLE cpuHandle,
                                      D3D12_GPU_DESCRIPTOR_HANDLE gpuHandle) {
        gGraphicsDevice.ImGuiFreeSrv(info, cpuHandle, gpuHandle);
    };

    ImGui_ImplWin32_Init(gMainWindow.GetNativeHandle());
    ImGui_ImplDX12_Init(&initInfo);
}

void DebugUI::BeginFrame([[maybe_unused]] GraphicsContext& ctx)
{
    ImGui_ImplDX12_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();

    ImGui::ShowDemoWindow();
}

void DebugUI::EndFrame(GraphicsContext& ctx)
{
    ImGui::Render();
    ImGui_ImplDX12_RenderDrawData(ImGui::GetDrawData(), ctx.cmdList);
}

void DebugUI::Shutdown()
{
    ImGui_ImplDX12_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();
}
} // namespace Graphics