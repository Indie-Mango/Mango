#pragma once
#include "Mango/Mango.hpp"
#include "Pit/Panel/ViewportPanel.hpp"

namespace Mango::Pit {
    class PitApp : public Application
    {
    public:
        PitApp(const std::vector<std::string>& args)
        {
            m_Panels.push_back(Unique<ViewportPanel>::Create(this));

            m_WindowClosedConnection = Engine::GetEventBus().Connect<WindowClosedEvent>([this](const WindowClosedEvent& e) {
                m_Running = false;
                return EventState::Continue;
            });

            m_WindowResizedConnection = Engine::GetEventBus().Connect<WindowResizedEvent>([this](const WindowResizedEvent& e) {
                Renderer::ResizeTarget(e.Window->GetWidth(), e.Window->GetHeight());
                return EventState::Continue;
            });
        }

        ~PitApp() override = default;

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
            for (auto& p : m_Panels)
                p->ImGuiRender();
        }

    private:
        std::vector<Unique<Panel>> m_Panels;

        EventConnection<WindowClosedEvent> m_WindowClosedConnection;
        EventConnection<WindowResizedEvent> m_WindowResizedConnection;
    };
} // namespace Mango::Pit
