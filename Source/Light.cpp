#include "Light.h"

Light CreateDirectionalLight(Math::Float3 strength, Math::Float3 direction)
{
    Light light{};
    light.type = LightType::Directional;
    light.direction =
        Math::Float3::FromVector(Math::Normalized(Math::Dir3{direction}));
    light.strength = strength;
    return light;
}
