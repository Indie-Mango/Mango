#pragma once
#include "Mango/Mango.hpp"
#include "Pit/Panel/Panel.hpp"

namespace Mango::Pit {
    class AssetPanel : public Panel
    {
    public:
        AssetPanel(PitApp* app);

        ~AssetPanel() override = default;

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
