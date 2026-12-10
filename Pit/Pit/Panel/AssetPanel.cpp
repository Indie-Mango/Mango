#include "AssetPanel.hpp"
#include "Pit/Pit.hpp"

namespace Mango::Pit {
    AssetPanel::AssetPanel(PitApp* app) : Panel(app)
    {
        ResourceHandle pic = ResourceManager::CreateResource<Picture>("Assets/Textures/Folder.jpg", ImageFormat::RGBA8Srgb);
        ResourceManager::LoadResource(pic);
        m_FolderIcon = Texture{pic};
        m_FolderIcon.GetImage()->RegisterToImGui();
        ResourceManager::Release(pic);
        pic = ResourceManager::CreateResource<Picture>("Assets/Textures/Model.png", ImageFormat::RGBA8Unorm);
        ResourceManager::LoadResource(pic);
        m_ModelIcon = Texture{pic};
        m_ModelIcon.GetImage()->RegisterToImGui();
        ResourceManager::Release(pic);
        pic = ResourceManager::CreateResource<Picture>("Assets/Textures/QuestionMark.jpg", ImageFormat::RGBA8Unorm);
        ResourceManager::LoadResource(pic);
        m_QuestionMarkIcon = Texture{pic};
        m_QuestionMarkIcon.GetImage()->RegisterToImGui();
        ResourceManager::Release(pic);

        m_CurrentDir = m_App->GetProjectPath() / "Assets";

        for (const auto& entry : std::filesystem::recursive_directory_iterator{m_CurrentDir})
        {
            if (!entry.is_directory() && entry.path().extension().string() == ".gltf")
            {
                AssetHandle asset = AssetManager::GetOrCreate(entry.path());
                ResourceManager::LoadResource(AssetManager::GetResource(asset));
            }
        }
    }

    AssetPanel::~AssetPanel()
    {
        for (const auto& entry : std::filesystem::recursive_directory_iterator{m_CurrentDir})
        {
            if (!entry.is_directory() && entry.path().extension().string() == ".gltf")
            {
                AssetHandle asset = AssetManager::GetOrCreate(entry.path());
                ResourceManager::UnloadResource(AssetManager::GetResource(asset));
            }
        }
    }

    void AssetPanel::ImGuiRender()
    {
        ImGui::Begin("Assets");

        const Path& assetPath = m_App->GetProjectPath() / "Assets";

        if (ImGui::Button("Up directory", ImVec2{160, 30}) && m_CurrentDir != assetPath)
        {
            m_CurrentDir = m_CurrentDir.parent_path();
        }

        ImGui::PushFont(ImGuiContext::SmallFont());

        Path nextDirPath;

        for (const auto& entry : std::filesystem::directory_iterator{m_CurrentDir})
        {
            ImGui::PushID(entry.path().filename().string().c_str());

            ImGui::BeginGroup();

            if (FileSystem::IsDirectory(entry))
            {
                if (ImGui::ImageButton("##icon", m_FolderIcon.GetImage()->GetImGuiTextureID(), ImVec2{80.0f, 80.0f}))
                {
                    nextDirPath = entry.path();
                }
            } else
            {
                if (entry.path().extension().string() == ".gltf")
                {
                    ImGui::Image(m_ModelIcon.GetImage()->GetImGuiTextureID(), ImVec2{80.0f, 80.0f});
                    if (ImGui::BeginDragDropSource(ImGuiDragDropFlags_SourceAllowNullID))
                    {
                        AssetDragDropPayload payload{.Handle = AssetManager::GetOrCreate(entry.path()), .Type = AssetType::Mesh};
                        ImGui::SetDragDropPayload("Asset", &payload, sizeof(payload));

                        ImGui::Image(m_ModelIcon.GetImage()->GetImGuiTextureID(), ImVec2{60.0f, 60.0f});

                        ImGui::EndDragDropSource();
                    }
                } else
                {
                    ImGui::Image(m_QuestionMarkIcon.GetImage()->GetImGuiTextureID(), ImVec2{80.0f, 80.0f});
                }
            }

            ImGui::Text("%s", entry.path().filename().string().c_str());

            ImGui::EndGroup();

            ImGui::PopID();

            float windowRight = ImGui::GetCursorScreenPos().x
                                    + ImGui::GetContentRegionAvail().x;

            float itemRight = ImGui::GetItemRectMax().x;
            float spacing = ImGui::GetStyle().ItemSpacing.x;

            if (windowRight - itemRight - spacing >= 100.0f)
                ImGui::SameLine();
        }

        ImGui::PopFont();

        ImGui::End();

        if (!nextDirPath.empty())
            m_CurrentDir = nextDirPath;
    }
} // namespace Mango::Pit
