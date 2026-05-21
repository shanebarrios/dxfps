#include "GLTFLoader.h"
#include "Core/File.h"
#include "Lib/Json.h"
#include "Lib/Span.h"

#define GLTF_FAIL(msg)                                                         \
    do                                                                         \
    {                                                                          \
        sErrReason = (msg);                                                    \
        return false;                                                          \
    } while (0)

namespace GLTF
{

static StringView sErrReason = {};

using Number = Json::Number;
using List = Json::Array;

static bool ParseScenes(const Json& json, Asset& asset)
{
    const auto scenes = json.Lookup<List>("scenes");
    if (!scenes)
        GLTF_FAIL("Missing top level scenes");

    asset.scenes.Reserve(scenes->Size());
    for (const Json& jsonScene : *scenes)
    {
        const auto nodes = jsonScene.Lookup<List>("nodes");
        if (!nodes)
            GLTF_FAIL("Scene is missing nodes list");

        Scene scene{};
        scene.nodes.Reserve(nodes->Size());

        for (const Json& jsonNode : *nodes)
        {
            const auto num = jsonNode.AsNumber();
            if (!num)
                GLTF_FAIL("Invalid scene node, expected integer");
            scene.nodes.Append(static_cast<u32>(*num));
        }
        asset.scenes.Append(Move(scene));
    }

    return true;
}

static bool ParseNodes(const Json& json, Asset& asset)
{
    auto nodes = json.Lookup<List>("nodes");
    if (!nodes)
        GLTF_FAIL("Missing top level nodes");

    asset.nodes.Reserve(nodes->Size());
    for (const Json& jsonNode : *nodes)
    {
        Node node{};
        if (auto name = jsonNode.Lookup<String>("name"))
        {
            node.name = *name;
        }
        if (auto children = jsonNode.Lookup<List>("children"))
        {
            node.children.Reserve(children->Size());
            for (auto& child : *children)
            {
                if (!child.AsNumber())
                    GLTF_FAIL("Invalid node child, expected integer");
                node.children.Append(static_cast<u32>(*child.AsNumber()));
            }
        }
        if (auto mesh = jsonNode.Lookup<Number>("mesh"))
        {
            node.meshIndex = static_cast<i32>(*mesh);
        }
        if (auto camera = jsonNode.Lookup<Number>("camera"))
        {
            node.camera = static_cast<i32>(*camera);
        }

        node.transform = Math::Mat4::Identity();

        if (auto matrix = jsonNode.Lookup<Json::Array>("matrix"))
        {
            if (matrix->Size() != 16)
                GLTF_FAIL("Invalid node matrix size, expected 16 elements");
            usize i = 0;
            float data[16];
            for (const auto& num : *matrix)
            {
                if (!num.AsNumber())
                    GLTF_FAIL(
                        "Invalid matrix element of node, expected number");
                data[i++] = static_cast<float>(*num.AsNumber());
            }
            node.transform = Math::Mat4{data};
        }
        if (auto scale = jsonNode.Lookup<Json::Array>("scale"))
        {
            if (scale->Size() != 3)
                GLTF_FAIL("Expected 3 elements for scale");

            auto scale0 = (*scale)[0].AsNumber();
            auto scale1 = (*scale)[1].AsNumber();
            auto scale2 = (*scale)[2].AsNumber();

            if (!scale0 || !scale1 || !scale2)
                GLTF_FAIL("One of scale elements is not a number");

            node.transform *= Math::Mat4::Scale(static_cast<float>(*scale0),
                                                static_cast<float>(*scale1),
                                                static_cast<float>(*scale2));
        }
        if (auto rotation = jsonNode.Lookup<Json::Array>("rotation"))
        {
            if (rotation->Size() != 4)
                GLTF_FAIL("Expected 4 elements for rotation");

            auto r0 = (*rotation)[0].AsNumber();
            auto r1 = (*rotation)[1].AsNumber();
            auto r2 = (*rotation)[2].AsNumber();
            auto r3 = (*rotation)[3].AsNumber();

            if (!r0 || !r1 || !r2 || !r3)
                GLTF_FAIL("One of rotation elements is not a number");

            node.transform *= Math::Mat4::QuaternionRotate(
                Math::Vec4{static_cast<float>(*r0), static_cast<float>(*r1),
                           static_cast<float>(*r2), static_cast<float>(*r3)});
        }
        if (auto translation = jsonNode.Lookup<Json::Array>("translation"))
        {
            if (translation->Size() != 3)
                GLTF_FAIL("Expected 3 elements for translation");

            auto t0 = (*translation)[0].AsNumber();
            auto t1 = (*translation)[1].AsNumber();
            auto t2 = (*translation)[2].AsNumber();

            if (!t0 || !t1 || !t2)
                GLTF_FAIL("One of translation elements is not a number");

            node.transform *= Math::Mat4::Translate(static_cast<float>(*t0),
                                                    static_cast<float>(*t1),
                                                    static_cast<float>(*t2));
        }
        asset.nodes.Append(Move(node));
    }
    return true;
}

static bool ParseMeshes(const Json& json, Asset& asset)
{
    auto meshes = json.Lookup<List>("meshes");
    if (!meshes)
        GLTF_FAIL("Missing top level meshes");

    asset.meshes.Reserve(meshes->Size());
    for (auto& mesh : *meshes)
    {
        auto primitives = mesh.Lookup<List>("primitives");
        if (!primitives)
            GLTF_FAIL("Mesh is missing primitives");

        Mesh m{};
        m.primitives.Reserve(primitives->Size());
        if (auto name = mesh.Lookup<String>("name"))
            m.name = *name;

        for (auto& primitive : *primitives)
        {
            auto attribs = primitive.Lookup<Json>("attributes");
            if (!attribs)
                GLTF_FAIL("Mesh is missing attributes");

            Primitive p{};

            if (auto position = attribs->Lookup<Number>("POSITION"))
                p.position = static_cast<i32>(*position);
            if (auto normal = attribs->Lookup<Number>("NORMAL"))
                p.normal = static_cast<i32>(*normal);
            if (auto tangent = attribs->Lookup<Number>("TANGENT"))
                p.tangent = static_cast<i32>(*tangent);
            if (auto uv0 = attribs->Lookup<Number>("TEXCOORD_0"))
                p.uv0 = static_cast<i32>(*uv0);
            if (auto uv1 = attribs->Lookup<Number>("TEXCOORD_1"))
                p.uv1 = static_cast<i32>(*uv1);
            if (auto color = attribs->Lookup<Number>("COLOR_0"))
                p.color = static_cast<i32>(*color);

            if (auto indices = primitive.Lookup<Number>("indices"))
                p.indices = static_cast<i32>(*indices);

            m.primitives.Append(p);
        }
        asset.meshes.Append(Move(m));
    }
    return true;
}

static bool ParseBuffers(const Json& json, Asset& asset, StringView basePath)
{
    auto buffers = json.Lookup<List>("buffers");
    if (!buffers)
        GLTF_FAIL("Missing top level buffers");

    asset.buffers.Reserve(buffers->Size());
    for (auto& buffer : *buffers)
    {
        auto uri = buffer.Lookup<String>("uri");
        auto byteLength = buffer.Lookup<Number>("byteLength");
        if (!byteLength || !uri)
            GLTF_FAIL("Missing required buffer properties");

        String bufferPath = String{basePath}.AppendPath(*uri);

        Buffer realBuffer{};
        File* file = gFileSystem.OpenFileRead(bufferPath);
        if (!file)
            GLTF_FAIL("Failed to open buffer file");
        realBuffer.data.Resize(static_cast<u32>(*byteLength));
        const int read =
            file->Read(realBuffer.data.Data(), realBuffer.data.Size());
        if (read < static_cast<int>(realBuffer.data.Size()))
            GLTF_FAIL("Failed to read entirety of buffer");
        gFileSystem.Close(file);

        asset.buffers.Append(Move(realBuffer));
    }

    return true;
}

static bool ParseBufferViews(const Json& json, Asset& asset)
{
    auto bufferViews = json.Lookup<List>("bufferViews");
    if (!bufferViews)
        GLTF_FAIL("Missing top level buffer views");

    asset.bufferViews.Reserve(bufferViews->Size());
    for (auto& bufferView : *bufferViews)
    {
        auto buffer = bufferView.Lookup<Number>("buffer");
        auto byteOffset = bufferView.Lookup<Number>("byteOffset");
        auto byteLength = bufferView.Lookup<Number>("byteLength");
        auto target = bufferView.Lookup<Number>("target");
        auto stride = bufferView.Lookup<Number>("byteStride");

        if (!buffer || !byteLength)
            GLTF_FAIL("Missing required properties of buffer view");

        BufferView view{};
        view.buffer = static_cast<u32>(*buffer);
        if (byteOffset)
            view.offset = static_cast<u32>(*byteOffset);
        view.length = static_cast<u32>(*byteLength);
        if (target)
            view.target = static_cast<BufferViewTarget>(*target);
        if (stride)
            view.stride = static_cast<u32>(*stride);

        asset.bufferViews.Append(Move(view));
    }

    return true;
}

static bool ParseAccessors(const Json& json, Asset& asset)
{
    auto accessors = json.Lookup<List>("accessors");
    if (!accessors)
        GLTF_FAIL("Missing top level accessors");

    asset.accessors.Reserve(accessors->Size());
    for (auto& accessor : *accessors)
    {
        auto bufferView = accessor.Lookup<Number>("bufferView");
        auto byteOffset = accessor.Lookup<Number>("byteOffset");
        auto componentType = accessor.Lookup<Number>("componentType");
        auto normalized = accessor.Lookup<bool>("normalized");
        auto count = accessor.Lookup<Number>("count");
        auto type = accessor.Lookup<String>("type");

        if (!componentType || !count || !type)
            GLTF_FAIL("Missing required properties of accessor");

        Accessor a{};
        // TODO: This is allowed to not be present.
        if (!bufferView)
            GLTF_FAIL("Missing buffer view of accessor");
        a.bufferView = static_cast<u32>(*bufferView);
        if (byteOffset)
            a.byteOffset = static_cast<u32>(*byteOffset);
        a.componentType = static_cast<ComponentType>(*componentType);
        if (normalized)
            a.normalized = *normalized;
        a.count = static_cast<u32>(*count);

        if (*type == "SCALAR")
            a.type = AccessorType::Scalar;
        else if (*type == "VEC2")
            a.type = AccessorType::Vec2;
        else if (*type == "VEC3")
            a.type = AccessorType::Vec3;
        else if (*type == "VEC4")
            a.type = AccessorType::Vec4;
        else if (*type == "MAT2")
            a.type = AccessorType::Mat2;
        else if (*type == "MAT3")
            a.type = AccessorType::Mat3;
        else if (*type == "MAT4")
            a.type = AccessorType::Mat4;
        else
            GLTF_FAIL("Got unexpected accessor type");

        asset.accessors.Append(Move(a));
    }

    return true;
}

// Treat any negative index as valid, not out of bounds
static bool Validate(const Asset& asset)
{

    for (const Scene& scene : asset.scenes)
    {
        for (u32 node : scene.nodes)
        {
            if (node >= asset.nodes.Size())
                GLTF_FAIL("Node index out of bounds");
        }
    }

    for (const Node& node : asset.nodes)
    {
        for (u32 child : node.children)
        {
            if (child >= asset.nodes.Size())
                GLTF_FAIL("Child node index out of bounds");
        }
        if (node.meshIndex >= static_cast<i32>(asset.meshes.Size()))
            GLTF_FAIL("Mesh index out of bounds");
        // TODO: Validate camera
    }

    for (const Mesh& mesh : asset.meshes)
    {
        for (const Primitive& p : mesh.primitives)
        {
            const i32 s = static_cast<i32>(asset.accessors.Size());
            if (p.position >= s || p.normal >= s || p.tangent >= s ||
                p.uv0 >= s || p.uv1 >= s || p.color >= s || p.indices >= s)
                GLTF_FAIL("Accessor index out of bounds");

            struct CT
            {
                ComponentType ct;
                bool normalized = false;
            };

            auto validateAccessorType = [&](i32 index, auto... allowed) {
                if (index < 0)
                    return true;

                const auto& a = asset.accessors[index];

                return ((a.type == allowed) || ...);
            };

            auto validateComponentType = [&](i32 index, auto... allowed) {
                if (index < 0)
                    return true;

                const auto& a = asset.accessors[index];

                return ((a.componentType == allowed.ct &&
                         a.normalized == allowed.normalized) ||
                        ...);
            };

            if (!validateAccessorType(p.position, AccessorType::Vec3) ||
                !validateComponentType(p.position,
                                       CT{ComponentType::SingleFloat}))
                GLTF_FAIL("Invalid position");

            if (!validateAccessorType(p.normal, AccessorType::Vec3) ||
                !validateComponentType(p.normal,
                                       CT{ComponentType::SingleFloat}))
                GLTF_FAIL("Invalid normal");

            if (!validateAccessorType(p.tangent, AccessorType::Vec4) ||
                !validateComponentType(p.tangent,
                                       CT{ComponentType::SingleFloat}))
                GLTF_FAIL("Invalid tangent");

            if (!validateAccessorType(p.uv0, AccessorType::Vec2) ||
                !validateComponentType(p.uv0, CT{ComponentType::SingleFloat},
                                       CT{ComponentType::UnsignedByte, true}))
                GLTF_FAIL("Invalid uv0");

            if (!validateAccessorType(p.uv1, AccessorType::Vec2) ||
                !validateComponentType(p.uv1, CT{ComponentType::SingleFloat},
                                       CT{ComponentType::UnsignedByte, true}))
                GLTF_FAIL("Invalid uv1");

            if (!validateAccessorType(p.color, AccessorType::Vec3,
                                      AccessorType::Vec4) ||
                !validateComponentType(p.color, CT{ComponentType::SingleFloat},
                                       CT{ComponentType::UnsignedByte, true}))
                GLTF_FAIL("Invalid color");
        }
    }

    for (const BufferView& bv : asset.bufferViews)
    {
        if (bv.buffer >= static_cast<u32>(asset.buffers.Size()) ||
            bv.offset + bv.length > asset.buffers[bv.buffer].data.Size())
            GLTF_FAIL("Buffer view out of bounds");
    }

    for (const Accessor& a : asset.accessors)
    {
        if (a.bufferView >= static_cast<u32>(asset.bufferViews.Size()))
            GLTF_FAIL("Buffer view index out of bounds");
        const BufferView& bv = asset.bufferViews[a.bufferView];
        const Buffer& b = asset.buffers[bv.buffer];
        const usize componentSize = detail::GetComponentSize(a.componentType);

        if (a.byteOffset % componentSize != 0 ||
            (a.byteOffset + bv.offset) % componentSize != 0)
            GLTF_FAIL("Accessor offset is not aligned properly");

        const usize elementSize =
            detail::GetAccessorComponentCount(a.type) * componentSize;
        if (bv.stride && bv.stride % componentSize != 0)
            GLTF_FAIL(
                "Buffer view stride is not aligned properly for attribute");

        const usize stride = bv.stride ? bv.stride : elementSize;
        if (a.byteOffset + bv.offset + stride * (a.count - 1) + elementSize >
            b.data.Size())
            GLTF_FAIL("Accessor view out of bounds");
    }

    return true;
}

Optional<Asset> Load(StringView path)
{
    Optional<Json> jsonOpt = Json::ParseFromFile(path);
    if (!jsonOpt || !jsonOpt->AsObject())
    {
        return {};
    }
    const Json& json = *jsonOpt;

    Asset asset{};

    const String basePath = String{path}.StripFileName();

    if (!ParseScenes(json, asset))
        return {};
    if (!ParseNodes(json, asset))
        return {};
    if (!ParseBuffers(json, asset, basePath))
        return {};
    if (!ParseBufferViews(json, asset))
        return {};
    if (!ParseAccessors(json, asset))
        return {};
    if (!ParseMeshes(json, asset))
        return {};
    if (!Validate(asset))
        return {};

    return asset;
}

StringView GetErrReason()
{
    return sErrReason;
}

} // namespace GLTF
