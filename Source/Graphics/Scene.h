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
