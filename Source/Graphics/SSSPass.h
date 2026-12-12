#pragma once

#include "Graphics/Graphics.h"

namespace Graphics
{
class SSSPass
{
  public:
    void Init();

    void Shutdown();

    // Writes result to diffuse
    Texture& Record(GraphicsContext& ctx, Texture& diffuse, Texture& depth,
                    Texture& tmp) const;

  private:
    Pipeline mPipeline{};

    static constexpr usize KernelWidth = 25;
    Array<Float4, KernelWidth> mKernel{};
    GPUBuffer mKernelBuffer{};
};
} // namespace Graphics
