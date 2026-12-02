#pragma once
#include "Mango/Base/Event.hpp"
#include "Mango/Base/Window.hpp"
#include "Mango/Memory/Arena.hpp"
#include "Mango/Resource/ResourceManager.hpp"

#include <string>
#include <vector>

namespace Mango {
    class Application;
    class Renderer;
    class ImGuiContext;

    class Engine
    {
    public:
        using AppCreateFunc = Application*(const std::vector<std::string>& args);

    public:
        Engine(const Engine&) = delete;
        Engine& operator=(const Engine&) = delete;

        Engine(Engine&&) = delete;
        Engine& operator=(Engine&&) = delete;

        static void Init(std::vector<std::string>&& args, Arena& arena, AppCreateFunc appCreateFn);
        static void Shutdown(Arena& arena);

        static Arena& GetArena();
        static EventBus& GetEventBus();

        static Window* GetWindow();

    private:
        Engine(std::vector<std::string>&& args, Arena& arena);
        ~Engine();

        static void Run();
        void RunImpl();

        void CreateState(AppCreateFunc appCreateFn);

    private:
        std::vector<std::string> m_Args;

        Arena& m_Arena;
        EventBus m_EventBus;

        Application* m_App = nullptr;
        Window* m_Window = nullptr;
        ImGuiContext* m_ImGuiContext = nullptr;

        friend class Main;
        friend class Arena;
    };
} // namespace Mango
