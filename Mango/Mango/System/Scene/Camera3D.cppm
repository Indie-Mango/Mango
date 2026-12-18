export module Mango.Scene:Camera3D;
import Mango.Core;
import std;
#include "Mango/Core/Macro/Macro.hpp"

export namespace Mango {
    struct Camera3D
    {
        F32 FOV{45.0f};
        F32 Aspect{16.0f / 9.0f};
        F32 Near{0.001f}, Far{1000.0f};

        Math::Vec3 Position{0};
        Math::Vec3 FrontDirection{0.0f, 0.0f, 1.0f};
        Math::Vec3 UpDirection{0.0f, 1.0f, 0.0f};

        void Update()
        {
            m_ViewMatrix = Math::LookAtRH(Position, Position + FrontDirection, UpDirection);
            m_ProjectionMatrix = Math::PerspectiveRH(Math::Radians(FOV), Aspect, Near, Far);
        }

        Math::Vec3 GetRightDirection() const { return Math::Normalize(Math::Cross(FrontDirection, UpDirection)); }

        void Resize(F32 width, F32 height)
        {
            ASSERT(width != 0 && height != 0, "Width or height can not be zero");
            Aspect = width / height;
        }

        const Math::Mat4& GetViewMatrix() const { return m_ViewMatrix; }
        const Math::Mat4& GetProjectionMatrix() const { return m_ProjectionMatrix; }

    private:
        Math::Mat4 m_ViewMatrix{1.0f};
        Math::Mat4 m_ProjectionMatrix{1.0f};
    };
} // namespace Mango
