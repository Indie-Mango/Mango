#pragma once
#include "AssetPanel.hpp"
#include "Mango/Mango.hpp"

namespace Mango::Pit {
    class SceneHierarchyPanel : public Panel
    {
    public:
        SceneHierarchyPanel(PitApp* app);
        ~SceneHierarchyPanel() override;

        SceneHierarchyPanel(const SceneHierarchyPanel& other) = delete;
        SceneHierarchyPanel& operator=(const SceneHierarchyPanel& other) = delete;

        SceneHierarchyPanel(SceneHierarchyPanel&& other) = delete;
        SceneHierarchyPanel& operator=(SceneHierarchyPanel&& other) = delete;

        void Update() override;
        void Render() override {}
        void ImGuiRender() override;

    private:
        void DrawNode(const Entity& entity);
        
    private:
        entt::entity m_SelectedEntity = entt::null;

        entt::entity m_PendingParent = entt::null;
        entt::entity m_PendingChild = entt::null;
    };
} // namespace Mango::Pit
