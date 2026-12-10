#pragma once
#include "Mango/Mango.hpp"
#include "Pit/Panel/Panel.hpp"

namespace Mango::Pit {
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
        AssetPanel(PitApp* app);
        ~AssetPanel() override;

        AssetPanel(const AssetPanel& other) = delete;
        AssetPanel& operator=(const AssetPanel& other) = delete;

        AssetPanel(AssetPanel&& other) = delete;
        AssetPanel& operator=(AssetPanel&& other) = delete;

        void Update() override {}
        void Render() override {}
        void ImGuiRender() override;

    private:
        Path m_CurrentDir;

        Texture m_FolderIcon;
        Texture m_ModelIcon;
        Texture m_QuestionMarkIcon;
    };
} // namespace Mango::Pit
