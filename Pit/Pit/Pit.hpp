#pragma once
#include "Mango/Mango.hpp"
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
        }

        ~PitApp() override { delete m_Launcher; }

        void Update(F32 ts) override
        {
            for (auto& p : m_Panels)
                p->Update();
        }

        void Render(F32 ts) const override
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

    private:
        void OpenPanels()
        {
            m_Panels.push_back(Unique<ViewportPanel>::Create(this));
            m_Panels.push_back(Unique<AssetPanel>::Create(this));
        }

    private:
        Launcher* m_Launcher;
        std::vector<Unique<Panel>> m_Panels;

        Path m_ProjectPath;

        EventConnection<WindowClosedEvent> m_WindowClosedConnection;
    };
} // namespace Mango::Pit
