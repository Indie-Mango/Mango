module Mango.Editor;

namespace Mango::Editor {
    void ViewportPanel::Update(F32 ts)
    {
        Window* window = Engine::GetWindow();
        if (window->GetMouseMode() == MouseMode::Disabled)
        {
            F32 camSpeed = 5.0f * ts;

            glm::vec2 mousePos = window->GetMousePos();
            glm::vec2 delta = mousePos - m_LastMousePos;

            constexpr F32 sensitivity = 0.1f;

            m_CameraRotation.x += delta.x * sensitivity;
            m_CameraRotation.y -= delta.y * sensitivity;
            m_CameraRotation.y = glm::clamp(m_CameraRotation.y, -89.0f, 89.0f);

            F32 yaw = glm::radians(m_CameraRotation.x);
            F32 pitch = glm::radians(m_CameraRotation.y);

            m_EditorCamera.FrontDirection = glm::normalize(glm::vec3(cos(yaw) * cos(pitch), sin(pitch), sin(yaw) * cos(pitch)));

            if (window->IsKeyPressed(Key::W))
                m_EditorCamera.Position += camSpeed * m_EditorCamera.FrontDirection;
            if (window->IsKeyPressed(Key::S))
                m_EditorCamera.Position -= camSpeed * m_EditorCamera.FrontDirection;
            if (window->IsKeyPressed(Key::D))
                m_EditorCamera.Position += camSpeed * m_EditorCamera.GetRightDirection();
            if (window->IsKeyPressed(Key::A))
                m_EditorCamera.Position -= camSpeed * m_EditorCamera.GetRightDirection();
        }

        m_LastMousePos = window->GetMousePos();
    }
} // namespace Mango::Editor
