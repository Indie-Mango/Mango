#pragma once
#include "Mango/Core/Filesystem.hpp"
#include "Mango/ImGui/ImGuiContext.hpp"

#include <imgui.h>

namespace Mango::Pit {
    struct Launcher
    {
    public:
        Launcher() = default;
        ~Launcher() = default;

        Launcher(const Launcher& other) = delete;
        Launcher& operator=(const Launcher& other) = delete;

        Launcher(Launcher&& other) = delete;
        Launcher& operator=(Launcher&& other) = delete;

        void ImGuiRender()
        {
            ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f));
            ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);

            ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);

            ImGui::Begin("Launch", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoResize);
            
            ImGui::PushFont(ImGuiContext::BoldFont());
            ImGui::Text("Welcome to Mango!");
            ImGui::PopFont();

            if (ImGui::InputText("Project path", m_Buf, sizeof(m_Buf)))
                m_Path = m_Buf;

            ImGui::SameLine();

            if (ImGui::Button("Open", ImVec2{60, 30}) && !m_Path.empty())
                OpenProject();

            ImGui::End();
            
            ImGui::PopStyleVar();
        }

        bool IsProjectOpen() const { return m_ProjectOpen; }

    private:
        void OpenProject()
        {
            if (!IsProject())
                CreateProject();

            m_ProjectOpen = true;
        }

        bool IsProject() const { return FileSystem::Exists(m_Path) && FileSystem::Exists(m_Path / "Assets"); }

        void CreateProject() const
        {
            FileSystem::CreateDirectories(m_Path);
            FileSystem::CreateDirectory(m_Path / "Assets");
        }

    private:
        Path m_Path;
        char m_Buf[512]{};

        bool m_ProjectOpen = false;
    };
} // namespace Mango::Pit
