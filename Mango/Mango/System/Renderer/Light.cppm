export module Mango.System:Renderer.Light;
import Mango.Core;
import std;

export namespace Mango {
    struct LightComponent
    {
        enum Type : U8
        {
            Directional = 1,
            Point = 2,
            Spot = 3
        };

        Math::Vec4 Position; // TODO: Use transform component, so scene->GetWorldTransform works
        Math::Vec4 Direction;
        Math::Vec4 Color{1.0f};
        F32 Strength = 10.0f;
        F32 Range = 20.0f;
        F32 InnerCos = Math::Cos(Math::Radians(12.5f));
        F32 OuterCos = Math::Cos(Math::Radians(18.0f));
        Math::IVec4 Type{0};
    };

    struct LightData
    {
        static constexpr U32 MaxLights = 64;

        LightComponent Lights[MaxLights];
        Math::IVec4 LightCount{0};
    };
} // namespace Mango
