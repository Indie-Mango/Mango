module;

export module Mango.Editor:SceneHierarchyPanel;
import :Panel;
import :EditorApp;

import Mango;

export namespace Mango::Editor {
    class SceneHierarchyPanel : public Panel
    {
    public:
        SceneHierarchyPanel(EditorApp* app);
        ~SceneHierarchyPanel() override;

        SceneHierarchyPanel(const SceneHierarchyPanel& other) = delete;
        SceneHierarchyPanel& operator=(const SceneHierarchyPanel& other) = delete;

        SceneHierarchyPanel(SceneHierarchyPanel&& other) = delete;
        SceneHierarchyPanel& operator=(SceneHierarchyPanel&& other) = delete;

        void Update(F32 ts) override;
        void FixedUpdate(F32 ts) override {}
        void Render() override {}
        void ImGuiRender() override;

    private:
        void DrawNode(const Entity& entity);

    private:
        entt::entity m_SelectedEntity = entt::null;

        entt::entity m_PendingParent = entt::null;
        entt::entity m_PendingChild = entt::null;
    };
} // namespace Mango::Editor
