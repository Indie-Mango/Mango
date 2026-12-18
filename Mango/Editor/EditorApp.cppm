export module Mango.Editor:EditorApp;
import :Launcher;
import :AssetPanel;
import Mango;

export namespace Mango::Editor {
    class EditorApp : public Application
    {
    public:
        EditorApp(const std::vector<std::string>& args);

        ~EditorApp() override { delete m_Launcher; }

        void Update(F32 ts) override
        {
            for (auto& p : m_Panels)
                p->Update(ts);
        }
        
        void FixedUpdate(F32 ts) override
        {
            
        }

        void Render(F32 ts) override
        {
            for (auto& p : m_Panels)
                p->Render();
        }

        void ImGuiRender(F32 ts) override
        {
            if (!m_Launcher)
                ImGui::DockSpaceOverViewport();

            for (auto& p : m_Panels)
                p->ImGuiRender();

            if (m_Launcher)
            {
                m_Launcher->ImGuiRender();

                if (m_Launcher->IsProjectOpen())
                {
                    m_ProjectPath = m_Launcher->GetProjectPath();

                    delete m_Launcher;
                    m_Launcher = nullptr;

                    OpenPanels();
                }
            }
        }

        const Path& GetProjectPath() { return m_ProjectPath; }
        Scene& GetScene() { return m_Scene; }

    private:
        void OpenPanels();


    private:
        Launcher* m_Launcher;
        std::vector<Unique<Panel>> m_Panels;

        Scene m_Scene;
        Camera3D m_EditorCamera;
        Math::Vec2 m_CameraRotation;
        Math::Vec2 m_LastMousePos;

        Path m_ProjectPath;

        EventConnection<WindowClosedEvent> m_WindowClosedConnection;
    };
} // namespace Mango::Editor
