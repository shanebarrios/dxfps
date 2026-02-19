#pragma once

#include "Common.h"
#include "Math.h"

enum class LightType : int
{
    Directional = 0,
    Point
};

inline constexpr usize MAX_LIGHTS = 16;

struct Light
{
    LightType type;
    Math::Float3 pad;
    Math::Float3 strength;
    float falloffStart;
    Math::Float3 direction;
    float falloffEnd;
    Math::Float3 position;
    float spotlightPower;
};

Light CreateDirectionalLight(Math::Float3 strength, Math::Float3 direction);
