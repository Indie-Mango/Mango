export module Mango.Editor:AssetPanel;
import :Panel;
import Mango;

export namespace Mango::Editor {
    enum class AssetType : U8
    {
        None,
        Mesh
    };

    struct AssetDragDropPayload
    {
        AssetHandle Handle = 0;
        AssetType Type = AssetType::None;
    };

    class AssetPanel : public Panel
    {
    public:
        AssetPanel(EditorApp* app);
        ~AssetPanel() override;

        AssetPanel(const AssetPanel& other) = delete;
        AssetPanel& operator=(const AssetPanel& other) = delete;

        AssetPanel(AssetPanel&& other) = delete;
        AssetPanel& operator=(AssetPanel&& other) = delete;

        void Update(F32 ts) override {}
        void FixedUpdate(F32 ts) override {}
        void Render() override {}
        void ImGuiRender() override;

    private:
        Path m_CurrentDir;

        Texture m_FolderIcon;
        Texture m_ModelIcon;
        Texture m_QuestionMarkIcon;
    };
} // namespace Mango::Editor
