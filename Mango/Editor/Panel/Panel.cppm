export module Mango.Editor:Panel;

import Mango;

export namespace Mango::Editor {
    class EditorApp;

    class Panel
    {
    public:
        Panel(EditorApp* app) : m_App(app) {}
        virtual ~Panel() = default;

        Panel(const Panel& other) = delete;
        Panel& operator=(const Panel& other) = delete;

        Panel(Panel&& other) = delete;
        Panel& operator=(Panel&& other) = delete;

        virtual void Update(F32 ts) = 0;
        virtual void FixedUpdate(F32 ts) = 0;
        virtual void Render() = 0;
        virtual void ImGuiRender() = 0;

    protected:
        EditorApp* m_App = nullptr;
    };
} // namespace Mango::Editor
