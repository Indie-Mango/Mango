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
        void FixedUpdate(F32 ts) override {}
        void Render() override;
        void ImGuiRender() override;

    private:
        Camera3D m_EditorCamera;
        Math::Vec2 m_CameraRotation;
        Math::Vec2 m_LastMousePos;

        Math::Vec2 m_ViewportSize;
    };
} // namespace Mango::Editor
