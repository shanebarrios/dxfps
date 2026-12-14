#include "SSSPass.h"
#include "Graphics/GraphicsDevice.h"
#include "Graphics/Renderer.h"
#include "Lib/Math.h"
#include "SSSShared.h"
#include <cmath>

namespace Graphics
{

// Values taken from
// https://www.activision.com/cdn/research/Separable_Subsurface_Scattering_Expanded_Technical_Report_NEW.pdf
// All in units of mm

static constexpr float MMToMeters(float mm)
{
    return mm * 0.001f;
}

void SSSPass::Init()
{
    auto& shaderStore = GetShaderStore();
    gGraphicsDevice.CreateComputePipeline(
        {.computeShader = shaderStore.GetShader("SSSSCS")}, mPipeline);
    // This is rarely (if ever) changed, so maybe this should be GPULocal, but
    // probably doesn't make a difference with small buffer. Test this.
    gGraphicsDevice.CreateBuffer(
        {.size = AlignUp(sizeof(Float4) * KernelWidth, 256),
         .stride = sizeof(Float4),
         .viewFlags = BufferView_Cbv,
         .access = BufferAccess::GPUUpload},
        mKernelBuffer);

    auto getXi = [](int i) {
        if (i < 0)
            return -SSS::KernelRadiusWorld;
        if (i >= KernelWidth)
            return SSS::KernelRadiusWorld;
        float t = -1.0f + i / ((KernelWidth - 1.0f) * 0.5f);
        t = t * Math::Abs(t);
        return t * SSS::KernelRadiusWorld;
    };

    const float w1 = SSS::W;
    const float w2 = 1.0f - SSS::W;
    Float3 sum{};

    for (int i = 0; i < KernelWidth; i++)
    {
        const float xiPrev = getXi(i - 1);
        const float xi = getXi(i);
        const float xiNext = getXi(i + 1);

        const float a = (xiPrev + xi) * 0.5f;
        const float b = (xi + xiNext) * 0.5f;

        Float3 AiN{};
        Float3 AiF{};

        for (usize j = 0; j < 3; j++)
        {
            // Integral of Gaussian from a to b for SigmaN and SigmaF
            AiN[j] =
                0.5f * (std::erff(b / (Math::Sqrt2 * SSS::SigmaN[j] * SSS::S)) -
                        std::erff(a / (Math::Sqrt2 * SSS::SigmaN[j] * SSS::S)));
            AiF[j] =
                0.5f * (std::erff(b / (Math::Sqrt2 * SSS::SigmaF[j] * SSS::S)) -
                        std::erff(a / (Math::Sqrt2 * SSS::SigmaF[j] * SSS::S)));
        }

        // The w component stores the sample offset, which has to be divided by
        // 1000 to convert from mm to meters
        mKernel[i] = Float4{AiN.x * w1 + AiF.x * w2, AiN.y * w1 + AiF.y * w2,
                            AiN.z * w1 + AiF.z * w2, MMToMeters(xi)};
        sum.x += mKernel[i].x;
        sum.y += mKernel[i].y;
        sum.z += mKernel[i].z;
    }

    // Normalization, to preserve energy
    for (int i = 0; i < KernelWidth; i++)
    {
        mKernel[i].x /= sum.x;
        mKernel[i].y /= sum.y;
        mKernel[i].z /= sum.z;
    }

    memcpy(mKernelBuffer.mapped, mKernel.Data(), sizeof(Float4) * KernelWidth);
}

void SSSPass::Shutdown()
{
    gGraphicsDevice.DestroyPipeline(mPipeline);
    gGraphicsDevice.DestroyBuffer(mKernelBuffer);
}

Texture& SSSPass::Record(GraphicsContext& ctx, Texture& diffuse, Texture& depth,
                         Texture& tmp) const
{
    ctx.InsertBarrier(&diffuse, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE);
    ctx.InsertBarrier(&depth, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE);
    ctx.InsertBarrier(&tmp, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    ctx.FlushBarriers();
    ctx.SetPipeline(&mPipeline);

    SSS::Constants constants{.diffuseTex = diffuse.GetSRVIndex(),
                             .depthTex = depth.GetSRVIndex(),
                             .outputTex = tmp.GetUAVIndex(),
                             .kernelBuffer = mKernelBuffer.GetCBVIndex(),
                             .dir = Float2(1.0f, 0.0f),
                             .sigmaMax = {MMToMeters(SSS::SigmaF.x * SSS::S),
                                          MMToMeters(SSS::SigmaF.y * SSS::S),
                                          MMToMeters(SSS::SigmaF.z * SSS::S)}};

    ctx.SetPushConstants(&constants, sizeof(constants), 0);

    const u32 groupCountX =
        Math::CeilingDiv(gGraphicsDevice.GetDisplayWidth(), 16);
    const u32 groupCountY =
        Math::CeilingDiv(gGraphicsDevice.GetDisplayHeight(), 16);
    ctx.Dispatch(groupCountX, groupCountY, 1);

    ctx.InsertBarrier(&diffuse, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    ctx.InsertBarrier(&tmp, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE);
    ctx.FlushBarriers();

    constants.dir = Float2{0.0f, 1.0f};
    constants.diffuseTex = tmp.GetSRVIndex();
    constants.outputTex = diffuse.GetUAVIndex();

    ctx.SetPushConstants(&constants, sizeof(constants), 0);
    ctx.Dispatch(groupCountX, groupCountY, 1);

    return diffuse;
}
} // namespace Graphics
