#pragma once
#include "Mango/Common/CommonTypes.hpp"
#include "Mango/Math/Math.hpp"

namespace Mango {
    struct Light
    {
        enum Type : U8
        {
            Directional = 1,
            Point = 2,
            Spot = 3
        };

        glm::vec4 Position{};
        glm::vec4 Direction{};
        glm::vec4 Color{1.0f};
        glm::vec4 Params{};
        glm::ivec4 Type{0};
    };

    struct LightData
    {
        static constexpr U32 MaxLights = 64;

        Light Lights[MaxLights];
        glm::ivec4 LightCount{0};
    };
} // namespace Mango
