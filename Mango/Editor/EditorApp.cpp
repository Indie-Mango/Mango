module Mango.Editor;

namespace Mango::Editor {
    EditorApp::EditorApp(const std::vector<std::string>& args)
    {
        m_WindowClosedConnection = Engine::GetEventBus().Connect<WindowClosedEvent>([this](const WindowClosedEvent& e) {
            m_Running = false;
            return EventState::Continue;
        });

        m_Launcher = new Launcher;

        Entity a = m_Scene.CreateEntity("a");
        Entity b = m_Scene.CreateEntity("b");
        b.SetParent(a);

        m_CameraRotation.X = Math::Degrees(Math::Atan2(m_EditorCamera.FrontDirection.Z, m_EditorCamera.FrontDirection.X));
        m_CameraRotation.Y = Math::Degrees(Math::Asin(Math::Clamp(m_EditorCamera.FrontDirection.Y, -1.0f, 1.0f)));
    }

    void EditorApp::OpenPanels()
    {
        m_Panels.push_back(Unique<ViewportPanel>::Create(this));
        m_Panels.push_back(Unique<SceneHierarchyPanel>::Create(this));
        m_Panels.push_back(Unique<AssetPanel>::Create(this));
    }
} // namespace Mango::Editor
