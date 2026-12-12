#pragma once

#include "Graphics/Graphics.h"
#include "Graphics/Material.h"
#include "Graphics/ShaderShared.h"
#include "Lib/DynArray.h"
#include "Lib/HashTable.h"
#include "Lib/Types.h"

using MaterialIndex = i32;
using MeshIndex = u32;

enum class PassType : u32
{
    Main,
    Transparent,
    Shadow,
    Count
};

enum class BlendMode : u32
{
    Opaque,
    Alpha,
    Additive,
    Premultiplied,
    Multiply,
    Count
};

enum class CullMode : u32
{
    None,
    Back,
    Front,
    Count
};

enum class ShaderType : u32
{
    PBR,
    Count
};

struct Material
{
    enum Flags : u32
    {
        None = 0,
        Dirty = 1 << 0,
        DoubleSided = 1 << 1,
        CastsShadow = 1 << 2
    };

    String name{};
    Float4 baseColorFactors = {1.0f, 1.0f, 1.0f, 1.0f};
    Float4 occRoughMetalNormalFactors = {1.0f, 1.0f, 1.0f, 1.0f};

    AssetHandle<Gfx::Texture> baseColorTex = {};
    AssetHandle<Gfx::Texture> occRoughMetalTex = {};
    AssetHandle<Gfx::Texture> normalTex = {};

    Float2 uvScale = {1.0f, 1.0f};
    Float2 uvTranslate = {0.0f, 0.0f};

    BlendMode blendMode = BlendMode::Opaque;
    ShaderType shaderType = ShaderType::PBR;
    float alphaCompare = 1.0f;
    u32 flags = Flags::Dirty | Flags::CastsShadow;
    float ior = 1.5f;
    float sssStrength = 0.0f;

    constexpr bool IsAlphaTested() const { return alphaCompare < 1.0f; }

    constexpr bool IsDirty() const { return flags & Flags::Dirty; }
    constexpr void ClearDirty() { flags &= ~Flags::Dirty; }

    void SetIOR(float val)
    {
        ior = val;
        flags |= Flags::Dirty;
    }

    void SetSSSStrength(float val)
    {
        sssStrength = val;
        flags |= Flags::Dirty;
    }

    void SetMetalFactor(float val)
    {
        occRoughMetalNormalFactors.z = val;
        flags |= Flags::Dirty;
    }
};

struct Light
{
    LightType type;
    Float3 color;
    Float3 position;
    Float3 direction;
    float cosInner; // Used for spot light only
    float cosOuter; // Used for spot light only
    Gfx::Texture depthTex;
    Math::Mat4 matrix;
};

union PipelineKey {
    struct
    {
        PassType passType : 4;
        u32 doubleSided : 1;
        u32 alphaTested : 1;
        ShaderType shaderType : 6;
        BlendMode blendMode : 3;
        u32 reserved : 17;
    } bits;
    u32 value;

    constexpr bool operator==(const PipelineKey& other) const
    {
        return value == other.value;
    }
};

template <> struct Hash<PipelineKey>
{
    u64 operator()(const PipelineKey& key) const { return key.value; }
};

// struct CPUGeometry
// {
//     DynArray<Vertex> vertices;
//     DynArray<u16> indices;
// };
//
// struct CPUPatchGeometry
// {
//     DynArray<Float3> vertices;
//     DynArray<u16> indices;
// };
