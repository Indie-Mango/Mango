#pragma once
#include "Mango/Common/CommonTypes.hpp"
#include "Mango/Math/Math.hpp"

namespace Mango {
    struct LightComponent
    {
        enum Type : U8
        {
            Directional = 1,
            Point = 2,
            Spot = 3
        };

        glm::vec4 Position{}; // TODO: Use transform component, so scene->GetWorldTransform works
        glm::vec4 Direction{};
        glm::vec4 Color{1.0f};
        F32 Strength = 10.0f;
        F32 Range = 20.0f;
        F32 InnerCos = glm::cos(glm::radians(12.5f));
        F32 OuterCos = glm::cos(glm::radians(18.0f));
        glm::ivec4 Type{0};
    };

    struct LightData
    {
        static constexpr U32 MaxLights = 64;

        LightComponent Lights[MaxLights];
        glm::ivec4 LightCount{0};
    };
} // namespace Mango
