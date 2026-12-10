#pragma once
#include "Mango/Mango.hpp"
#include "Panel/SceneHierarchyPanel.hpp"
#include "Pit/Launcher.hpp"
#include "Pit/Panel/AssetPanel.hpp"
#include "Pit/Panel/ViewportPanel.hpp"

namespace Mango::Pit {
    class PitApp : public Application
    {
    public:
        PitApp(const std::vector<std::string>& args)
        {
            m_WindowClosedConnection = Engine::GetEventBus().Connect<WindowClosedEvent>([this](const WindowClosedEvent& e) {
                m_Running = false;
                return EventState::Continue;
            });

            m_Launcher = new Launcher;

            Entity a = m_Scene.CreateEntity("a");
            Entity b = m_Scene.CreateEntity("b");
            b.SetParent(a);

            m_CameraRotation.x = glm::degrees(atan2(m_EditorCamera.FrontDirection.z, m_EditorCamera.FrontDirection.x));
            m_CameraRotation.y = glm::degrees(asin(glm::clamp(m_EditorCamera.FrontDirection.y, -1.0f, 1.0f)));
        }

        ~PitApp() override { delete m_Launcher; }

        void Update(F32 ts) override
        {
            if (!m_Launcher)
            {
                float camSpeed = 5.0f * ts;

                Window* w = Engine::GetWindow();

                glm::vec2 mousePos = w->GetMousePos();
                glm::vec2 delta = mousePos - m_LastMousePos;

                m_LastMousePos = mousePos;

                if (w->IsMouseButtonPressed(Mouse::RIGHT))
                {
                    constexpr float sensitivity = 0.1f;

                    m_CameraRotation.x += delta.x * sensitivity;
                    m_CameraRotation.y -= delta.y * sensitivity;
                    m_CameraRotation.y = glm::clamp(m_CameraRotation.y, -89.0f, 89.0f);

                    float yaw = glm::radians(m_CameraRotation.x);
                    float pitch = glm::radians(m_CameraRotation.y);

                    m_EditorCamera.FrontDirection =
                            glm::normalize(glm::vec3(cos(yaw) * cos(pitch), sin(pitch), sin(yaw) * cos(pitch)));

                    if (w->IsKeyPressed(Key::W))
                        m_EditorCamera.Position += camSpeed * m_EditorCamera.FrontDirection;
                    if (w->IsKeyPressed(Key::S))
                        m_EditorCamera.Position -= camSpeed * m_EditorCamera.FrontDirection;
                    if (w->IsKeyPressed(Key::D))
                        m_EditorCamera.Position += camSpeed * m_EditorCamera.GetRightDirection();
                    if (w->IsKeyPressed(Key::A))
                        m_EditorCamera.Position -= camSpeed * m_EditorCamera.GetRightDirection();
                }

                m_LastMousePos = w->GetMousePos();
            }

            for (auto& p : m_Panels)
                p->Update();
        }

        void Render(F32 ts) override
        {
            m_EditorCamera.Resize(Engine::GetWindow()->GetWidth(), Engine::GetWindow()->GetHeight());

            for (auto& p : m_Panels)
                p->Render();

            Renderer3D::DrawScene(m_Scene, m_EditorCamera);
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
        void OpenPanels()
        {
            m_Panels.push_back(Unique<ViewportPanel>::Create(this));
            m_Panels.push_back(Unique<SceneHierarchyPanel>::Create(this));
            m_Panels.push_back(Unique<AssetPanel>::Create(this));
        }

    private:
        Launcher* m_Launcher;
        std::vector<Unique<Panel>> m_Panels;

        Scene m_Scene;
        Camera3D m_EditorCamera;
        glm::vec2 m_CameraRotation;
        glm::vec2 m_LastMousePos;

        Path m_ProjectPath;

        EventConnection<WindowClosedEvent> m_WindowClosedConnection;
    };
} // namespace Mango::Pit
