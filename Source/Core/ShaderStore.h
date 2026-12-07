#pragma once

#include "Core/Memory.h"
#include "Graphics/Graphics.h"
#include "Lib/HashTable.h"
#include "Lib/String.h"

namespace Graphics
{

class ShaderStore
{
  public:
    void Init();

    void Shutdown();

    Shader GetShader(StringID name);

  private:
    Arena mArena{};
    HashTable<StringID, Shader> mShaders{};
};
} // namespace Graphics
