export module Mango.Editor:ViewportPanel;
import :Panel;
import :EditorApp;

namespace Mango::Editor {
    class ViewportPanel : public Panel
    {
    public:
        ViewportPanel(EditorApp* app) : Panel(app)
        {
            Shared<Image>& targetImage = Renderer::GetTargetImage();
            targetImage->RegisterToImGui();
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

        void Update() override {}

        void Render() override {}

        void ImGuiRender() override
        {
            Shared<Image>& targetImage = Renderer::GetTargetImage();

            ImGui::Begin("Viewport", nullptr, ImGuiWindowFlags_NoDecoration);

            ImGui::Image(ImTextureRef{targetImage->GetImGuiTextureID()}, ImGui::GetContentRegionAvail());

            ImGui::End();
        }
    };
} // namespace Mango::Editor
