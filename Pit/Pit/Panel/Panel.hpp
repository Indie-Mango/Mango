#pragma once

namespace Mango::Pit {
    class PitApp;

    class Panel
    {
    public:
        Panel(PitApp* app) : m_App(app) {}
        virtual ~Panel() = default;

        Panel(const Panel& other) = delete;
        Panel& operator=(const Panel& other) = delete;

        Panel(Panel&& other) = delete;
        Panel& operator=(Panel&& other) = delete;

        virtual void Update() = 0;
        virtual void Render() = 0;
        virtual void ImGuiRender() = 0;

    protected:
        PitApp* m_App = nullptr;
    };
} // namespace Mango::Pit
