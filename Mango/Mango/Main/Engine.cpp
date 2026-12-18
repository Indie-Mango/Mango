module;
#include "Mango/Core/Debug/Profile.hpp"

module Mango.Main;
import std;
import Mango.Core;
import Mango.External;
import Mango.System;

namespace Mango {
    namespace {
        Engine* s_Engine = nullptr;
    }

    Engine::Engine(std::vector<std::string>&& args, Arena& arena) : m_Args(std::move(args)), m_Arena(arena) {}

    Engine::~Engine()
    {
        Renderer::WaitIdle();

        {
            MANGO_PROFILE_SCOPE_NAMED("App destruction")
            delete m_App;
        }

        ResourceManager::Shutdown();

        delete m_ImGuiContext;

        Renderer::Shutdown();

        m_Arena.Destroy(m_Window);
        WindowContext::Destroy();
    }

    void Engine::Init(std::vector<std::string>&& args, Arena& arena, AppCreateFunc appCreateFn)
    {
        MANGO_PROFILE_SCOPE()

        s_Engine = arena.Create<Engine>(std::move(args), arena);
        s_Engine->CreateState(appCreateFn);
    }

    void Engine::Shutdown(Arena& arena)
    {
        MANGO_PROFILE_SCOPE()

        arena.Destroy<Engine>(s_Engine);
    }

    Arena& Engine::GetArena() { return s_Engine->m_Arena; }

    EventBus& Engine::GetEventBus() { return s_Engine->m_EventBus; }

    Window* Engine::GetWindow() { return s_Engine->m_Window; }

    void Engine::Run()
    {
        MANGO_PROFILE_SCOPE()

        s_Engine->RunImpl();
    }

    void Engine::RunImpl()
    {
        TimeStep ts;
        F32 accumulatedTime = 0.0f;

        while (m_App->IsRunning())
        {
            MANGO_PROFILE_SCOPE_NAMED("Frame")

            ts.Update();
            accumulatedTime += ts.Time;

            {
                MANGO_PROFILE_SCOPE_NAMED("Update")
                m_App->Update(ts.Time);
            }

            while (accumulatedTime - m_FixedTimeStep >= m_FixedTimeStep)
            {
                MANGO_PROFILE_SCOPE_NAMED("Fixed Update")
                m_App->FixedUpdate(m_FixedTimeStep);
                accumulatedTime -= m_FixedTimeStep;
            }

            {
                MANGO_PROFILE_SCOPE_NAMED("Rendering")

                if (m_Window->CanRender() && Renderer::BeginFrame())
                {
                    m_App->Render(ts.Time);

                    m_ImGuiContext->BeginFrame();
                    m_App->ImGuiRender(ts.Time);
                    m_ImGuiContext->EndFrame();

                    Renderer::EndFrame();
                }
            }

            {
                MANGO_PROFILE_SCOPE_NAMED("Event handling")
                WindowContext::PollEvents();
                m_EventBus.Update();
            }
        }
    }

    void Engine::CreateState(AppCreateFunc appCreateFn)
    {
        FileSystem::CreateCacheDirectories("Mango-Cache");

        WindowContext::Create();
        m_Window = m_Arena.Create<Window>(WindowInfo{});

        Renderer::Init(m_Window);

        m_ImGuiContext = ImGuiContext::Create(m_Window);

        ResourceManager::Init();

        {
            MANGO_PROFILE_SCOPE_NAMED("App creation")
            m_App = appCreateFn(m_Args);
        }
    }
} // namespace Mango
