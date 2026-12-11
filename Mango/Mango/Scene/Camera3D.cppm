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

        glm::vec3 Position{0};
        glm::vec3 FrontDirection{0.0f, 0.0f, 1.0f};
        glm::vec3 UpDirection{0.0f, 1.0f, 0.0f};

        void Update()
        {
            m_ViewMatrix = glm::lookAt(Position, Position + FrontDirection, UpDirection);

            m_ProjectionMatrix = glm::perspectiveZO(glm::radians(FOV), Aspect, Near, Far);
            m_ProjectionMatrix[1][1] *= -1.0f;
        }

        glm::vec3 GetRightDirection() const { return glm::normalize(glm::cross(FrontDirection, UpDirection)); }

        void Resize(F32 width, F32 height)
        {
            ASSERT(width != 0 && height != 0, "Width or height can not be zero");
            Aspect = width / height;
        }

        const glm::mat4& GetViewMatrix() const { return m_ViewMatrix; }
        const glm::mat4& GetProjectionMatrix() const { return m_ProjectionMatrix; }

    private:
        glm::mat4 m_ViewMatrix{1.0f};
        glm::mat4 m_ProjectionMatrix{1.0f};
    };
} // namespace Mango
