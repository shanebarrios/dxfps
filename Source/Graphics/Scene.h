#pragma once
#include "Graphics/RenderCommon.h"

struct SceneNode
{
    Math::Mat4 localTransform;
    Math::Mat4 worldTransform;

    u32 parentIndex;
    u32 firstChildIndex;
    u32 nextSiblingIndex;

    u32 meshIndex;
};

struct Scene
{
    DynArray<SceneNode> nodes;
    DynArray<Mesh> meshes;
    DynArray<Material> materials;
    u32 firstNode;
};

template <bool IsConst> struct SceneNodeIterator
{
    using ValueType = SceneNode;
    using SceneRef = Conditional<IsConst, const Scene&, Scene&>::Type;
    using Ref = Conditional<IsConst, const SceneNode&, SceneNode&>::Type;

    SceneRef scene;
    u32 curIndex;

    SceneNodeIterator(SceneRef scene, u32 index) : scene{scene}, curIndex{index}
    {
    }

    SceneNodeIterator& operator++()
    {
        curIndex = scene.nodes[curIndex].nextSiblingIndex;
        return *this;
    }

    Ref operator*() const { return scene.nodes[curIndex]; }

    bool operator!=(const SceneNodeIterator& other) const
    {
        return curIndex != other.curIndex;
    }

    bool operator==(const SceneNodeIterator& other) const
    {
        return curIndex == other.curIndex;
    }
};

template <bool IsConst> struct SceneNodeRangeBase
{
    using SceneRef = Conditional<IsConst, const Scene&, Scene&>::Type;
    SceneRef scene;
    u32 firstIndex;

    SceneNodeRangeBase(SceneRef scene_, u32 firstIndex_)
        : scene{scene_}, firstIndex{firstIndex_}
    {
    }

    SceneNodeIterator<IsConst> begin() const { return {scene, firstIndex}; }
    SceneNodeIterator<IsConst> end() const { return {scene, 0}; }
};

using SceneNodeRange = SceneNodeRangeBase<false>;
using ConstSceneNodeRange = SceneNodeRangeBase<true>;
