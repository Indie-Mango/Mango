export module Mango.Editor:ViewportPanel;
import :Panel;
import :EditorApp;

export namespace Mango::Editor {
    class ViewportPanel : public Panel
    {
    public:
        ViewportPanel(EditorApp* app) : Panel(app)
        {
            Shared<Image>& targetImage = Renderer::GetTargetImage();
            targetImage->RegisterToImGui();

            m_ViewportSize = Engine::GetWindow()->GetSize();
        }

        ~ViewportPanel() override
        {
            Shared<Image>& targetImage = Renderer::GetTargetImage();
            targetImage->UnRegisterFromImGui();
        }

        ViewportPanel(const ViewportPanel& other) = delete;
        ViewportPanel& operator=(const ViewportPanel& other) = delete;

        ViewportPanel(ViewportPanel&& other) = delete;
        ViewportPanel& operator=(ViewportPanel&& other) = delete;

        void Update(F32 ts) override;

        void Render() override
        {
            m_EditorCamera.Resize(m_ViewportSize.x, m_ViewportSize.y);
            Renderer3D::DrawScene(m_App->GetScene(), m_EditorCamera);
        }

        void ImGuiRender() override
        {
            Shared<Image>& targetImage = Renderer::GetTargetImage();

            ImGui::Begin("Viewport", nullptr, ImGuiWindowFlags_NoDecoration);
            m_ViewportSize = {ImGui::GetContentRegionAvail().x, ImGui::GetContentRegionAvail().y};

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

    private:
        Camera3D m_EditorCamera;
        glm::vec2 m_CameraRotation{};
        glm::vec2 m_LastMousePos{};

        glm::vec2 m_ViewportSize{};
    };
} // namespace Mango::Editor
