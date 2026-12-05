#pragma once

#include "Lib/DynArray.h"
#include "Lib/MatrixMath.h"
#include "Lib/String.h"
#include "Lib/Utility.h"

namespace GLTF
{
struct Node
{
    DynArray<u32> children;
    i32 meshIndex = -1;
    i32 camera = -1;
    Math::Mat4 transform;
    String name;
};

struct Scene
{
    DynArray<u32> nodes{};
};

struct Primitive
{
    i32 position = -1;
    i32 normal = -1;
    i32 tangent = -1;
    i32 uv0 = -1;
    i32 uv1 = -1;
    i32 color = -1;
    i32 indices = -1;
    i32 material = -1;
};

struct Mesh
{
    DynArray<Primitive> primitives;
    String name;
};

struct Buffer
{
    DynArray<u8> data;
};

enum class BufferViewTarget
{
    None,
    Vertex = 34962,
    Index = 34963
};

struct BufferView
{
    u32 buffer;
    u32 offset;
    u32 length;
    u32 stride;
    BufferViewTarget target;
};

enum class AccessorType
{
    Scalar,
    Vec2,
    Vec3,
    Vec4,
    Mat2,
    Mat3,
    Mat4
};

enum class ComponentType
{
    None = 0,
    SignedByte = 5120,
    UnsignedByte = 5121,
    SignedShort = 5122,
    UnsignedShort = 5123,
    UnsignedInt = 5125,
    SingleFloat = 5126,
};

struct TextureInfo
{
    u32 index = 0;
    u32 texCoord = 0;
};

struct NormalTextureInfo
{
    u32 index = 0;
    u32 texCoord = 0;
    float scale = 1.0f;
};

struct OcclusionTextureInfo
{
    u32 index = 0;
    u32 texCoord = 0;
    float strength = 1.0f;
};

struct PBRMetallicRoughness
{
    Float4 baseColorFactor = {1.0f, 1.0f, 1.0f, 1.0f};
    Optional<TextureInfo> baseColorTexture = {};
    float metallicFactor = 1.0f;
    float roughnessFactor = 1.0f;
    Optional<TextureInfo> metallicRoughnessTexture = {};
};

enum class AlphaMode
{
    Opaque,
    Mask,
    Blend
};

struct Material
{
    String name = "";
    PBRMetallicRoughness pbrMetallicRoughness = {};
    Optional<NormalTextureInfo> normalTextureInfo = {};
    Optional<OcclusionTextureInfo> occlusionTextureInfo = {};
    Optional<TextureInfo> emissiveTexture = {};
    Float3 emissiveFactor = {0.0f, 0.0f, 0.0f};
    AlphaMode alphaMode = AlphaMode::Opaque;
    float alphaCutoff = 0.5f;
    bool32 doubleSided = false;
};

enum class MimeType
{
    Null,
    Jpeg,
    Png
};

struct Image
{
    String name = "";
    String uri = "";
    MimeType mimeType = MimeType::Null;
    i32 bufferView = -1;
};

enum class MagFilter
{
    Nearest = 9728,
    Linear = 9729
};

enum class MinFilter
{
    Nearest = 9728,
    Linear = 9729,
    NearestMipmapNearest = 9984,
    LinearMipmapNearest = 9985,
    NearestMipmapLinear = 9986,
    LinearMipmapLinear = 9987
};

enum class TextureWrap
{
    ClampToEdge = 33071,
    MirroredRepeat = 33648,
    Repeat = 10497
};

struct Sampler
{
    String name = "";
    MagFilter magFilter = MagFilter::Linear;
    MinFilter minFilter = MinFilter::Linear;
    TextureWrap wrapS = TextureWrap::Repeat;
    TextureWrap wrapT = TextureWrap::Repeat;
};

struct Texture
{
    String name = "";
    i32 sampler = -1;
    i32 source = -1;
};

struct Accessor
{
    AccessorType type;
    ComponentType componentType;
    u32 bufferView;
    u32 byteOffset;
    bool normalized;
    u32 count;
};

struct Asset
{
    DynArray<Scene> scenes;
    DynArray<Node> nodes;
    DynArray<Mesh> meshes;
    DynArray<Buffer> buffers;
    DynArray<BufferView> bufferViews;
    DynArray<Accessor> accessors;
    DynArray<Material> materials;
    DynArray<Texture> textures;
    DynArray<Sampler> samplers;
    DynArray<Image> images;
    i32 defaultScene = -1;
};

Optional<Asset> Load(StringView path);

StringView GetErrReason();

namespace detail
{
template <typename T> struct AccessorTraits;

static_assert(IsIntegralV<uint16_t>, "Not integral");
template <typename T>
    requires IsIntegralV<T> || IsFloatingPointV<T>
struct AccessorTraits<T>
{
    static constexpr AccessorType EnumType = AccessorType::Scalar;
    using ComponentType = T;
};

template <> struct AccessorTraits<Float2>
{
    static constexpr AccessorType EnumType = AccessorType::Vec2;
    using ComponentType = float;
};

template <> struct AccessorTraits<Float3>
{
    static constexpr AccessorType EnumType = AccessorType::Vec3;
    using ComponentType = float;
};

template <> struct AccessorTraits<Float4>
{
    static constexpr AccessorType EnumType = AccessorType::Vec4;
    using ComponentType = float;
};

inline constexpr usize GetComponentSize(ComponentType type)
{
    switch (type)
    {
    case ComponentType::SignedByte:
    case ComponentType::UnsignedByte: return 1;
    case ComponentType::SignedShort:
    case ComponentType::UnsignedShort: return 2;
    case ComponentType::UnsignedInt:
    case ComponentType::SingleFloat: return 4;
    default: return 0;
    }
}

inline constexpr usize GetAccessorComponentCount(AccessorType type)
{
    switch (type)
    {
    case AccessorType::Scalar: return 1;
    case AccessorType::Vec2: return 2;
    case AccessorType::Vec3: return 3;
    case AccessorType::Vec4:
    case AccessorType::Mat2: return 4;
    case AccessorType::Mat3: return 9;
    case AccessorType::Mat4: return 16;
    default: return 0;
    }
}

template <typename T>
inline T ReadComponent(const u8* mem, ComponentType compType,
                       bool normalize = false)
{
    switch (compType)
    {
    case ComponentType::SignedByte: {
        i8 value;
        memcpy(&value, mem, 1);
        if (normalize)
            return static_cast<T>(value) / static_cast<T>(INT8_MAX);
        return static_cast<T>(value);
    }
    case ComponentType::UnsignedByte: {
        u8 value = mem[0];
        if (normalize)
            return static_cast<T>(value) / static_cast<T>(UINT8_MAX);
        return static_cast<T>(value);
    }
    case ComponentType::SignedShort: {
        i16 value;
        memcpy(&value, mem, 2);
        if (normalize)
            return static_cast<T>(value) / static_cast<T>(INT16_MAX);
        return static_cast<T>(value);
    }
    case ComponentType::UnsignedShort: {
        u16 value;
        memcpy(&value, mem, 2);
        if (normalize)
            return static_cast<T>(value) / static_cast<T>(UINT16_MAX);
        return static_cast<T>(value);
    }
    case ComponentType::UnsignedInt: {
        u32 value;
        memcpy(&value, mem, 4);
        if (normalize)
            return static_cast<T>(value) / static_cast<T>(UINT32_MAX);
        return static_cast<T>(value);
    }
    case ComponentType::SingleFloat: {
        float value;
        memcpy(&value, mem, 4);
        return static_cast<T>(value);
    }
    default: return T{};
    }
}

template <typename T, typename F, bool WithIndices>
inline bool IterateAccessorImpl(const Asset& asset, const Accessor& accessor,
                                F&& f)
{
    if (detail::AccessorTraits<T>::EnumType != accessor.type)
        return false;

    const BufferView& bv = asset.bufferViews[accessor.bufferView];
    const Buffer& b = asset.buffers[bv.buffer];

    using TComponent = typename detail::AccessorTraits<T>::ComponentType;

    const usize componentSize =
        detail::GetComponentSize(accessor.componentType);
    const usize componentCount =
        detail::GetAccessorComponentCount(accessor.type);
    const usize elementSize = componentSize * componentCount;

    const usize stride = bv.stride ? bv.stride : elementSize;
    const u8* base = b.data.Data() + accessor.byteOffset + bv.offset;

    static constexpr usize maxComponents = 16;

    for (usize i = 0; i < accessor.count; i++)
    {
        TComponent components[maxComponents];
        for (usize j = 0; j < componentCount; j++)
        {
            auto component = ReadComponent<TComponent>(
                base + stride * i + componentSize * j, accessor.componentType);
            components[j] = component;
        }
        T t;
        memcpy(&t, components, componentCount * sizeof(TComponent));
        if constexpr (WithIndices)
            Forward<F>(f)(t, i);
        else
            Forward<F>(f)(t);
    }

    return true;
}
} // namespace detail

template <typename T, typename F>
inline bool IterateAccessor(const Asset& asset, const Accessor& accessor, F&& f)
{
    return detail::IterateAccessorImpl<T, F, false>(asset, accessor,
                                                    Forward<F>(f));
}

template <typename T, typename F>
inline bool IterateAccessorWithIndex(const Asset& asset,
                                     const Accessor& accessor, F&& f)
{
    return detail::IterateAccessorImpl<T, F, true>(asset, accessor,
                                                   Forward<F>(f));
}
} // namespace GLTF
