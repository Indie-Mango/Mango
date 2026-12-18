module Mango.Editor;

namespace Mango::Editor {
    void ViewportPanel::Update(F32 ts)
    {
        Window* window = Engine::GetWindow();
        if (window->GetMouseMode() == MouseMode::Disabled)
        {
            F32 camSpeed = 5.0f * ts;

            Math::Vec2 mousePos = window->GetMousePos();
            Math::Vec2 delta = mousePos - m_LastMousePos;

            constexpr F32 sensitivity = 0.1f;

            m_CameraRotation.X += delta.X * sensitivity;
            m_CameraRotation.Y -= delta.Y * sensitivity;
            m_CameraRotation.Y = Math::Clamp(m_CameraRotation.Y, -89.0f, 89.0f);

            F32 yaw = Math::Radians(m_CameraRotation.X);
            F32 pitch = Math::Radians(m_CameraRotation.Y);

            m_EditorCamera.FrontDirection = Math::Normalize(Math::Vec3{cos(yaw) * cos(pitch), sin(pitch), sin(yaw) * cos(pitch)});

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
    
    void ViewportPanel::Render()
    {
        m_EditorCamera.Resize(m_ViewportSize.X, m_ViewportSize.Y);
        Renderer3D::DrawScene(m_App->GetScene(), m_EditorCamera);
    }

    void ViewportPanel::ImGuiRender()
    {
        Shared<Image>& targetImage = Renderer::GetTargetImage();

        ImGui::Begin("Viewport", nullptr, ImGuiWindowFlags_NoDecoration);
        m_ViewportSize = Math::Vec2{ImGui::GetContentRegionAvail().x, ImGui::GetContentRegionAvail().y};

        ImGui::Image(ImTextureRef{targetImage->GetImGuiTextureID()}, ImGui::GetContentRegionAvail());

        if (ImGui::IsWindowHovered())
        {
            if (ImGui::IsKeyPressed(ImGuiKey_MouseRight))
                Engine::GetWindow()->SetMouseMode(MouseMode::Disabled);
        }

        if (ImGui::IsKeyPressed(ImGuiKey_Escape))
            Engine::GetWindow()->SetMouseMode(MouseMode::Normal);

        ImGui::End();
    }
} // namespace Mango::Editor
