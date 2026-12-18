module;
#include <imgui.h>
module Mango.Editor;
#include "Mango/Core/Macro/Macro.hpp"

namespace Mango::Editor {
    SceneHierarchyPanel::SceneHierarchyPanel(EditorApp* app) : Panel(app) {}

    SceneHierarchyPanel::~SceneHierarchyPanel() = default;

    void SceneHierarchyPanel::Update(F32 ts)
    {
        if (m_PendingParent != entt::null && m_PendingChild != entt::null)
            Entity{m_PendingChild, &m_App->GetScene()}.SetParent(Entity{m_PendingParent, &m_App->GetScene()});

        m_PendingParent = entt::null;
        m_PendingChild = entt::null;

        if (m_SelectedEntity != entt::null && Engine::GetWindow()->IsKeyPressed(Key::KEY_DELETE))
        {
            m_App->GetScene().DestroyEntity(m_SelectedEntity);
            m_SelectedEntity = entt::null;
        }
    }

    void SceneHierarchyPanel::ImGuiRender()
    {
        ImGui::Begin("Scene Hierarchy");

        Scene& scene = m_App->GetScene();

        if (ImGui::Button("+", ImVec2{ImGui::GetContentRegionAvail().x, 25}))
        {
            ImGui::OpenPopup("CreateEntityPopup");
        }

        if (ImGui::BeginPopup("CreateEntityPopup"))
        {
            if (ImGui::BeginMenu("Light"))
            {
                if (ImGui::MenuItem("Directional Light"))
                    scene.CreateEntity("Directional Light").AddComponent<LightComponent>().Type.X = LightComponent::Directional;

                if (ImGui::MenuItem("Point Light"))
                    scene.CreateEntity("Point Light").AddComponent<LightComponent>().Type.X = LightComponent::Point;

                if (ImGui::MenuItem("Spot Light"))
                    scene.CreateEntity("Spot Light").AddComponent<LightComponent>().Type.X = LightComponent::Spot;

                ImGui::EndMenu();
            }

            ImGui::EndPopup();
        }

        for (entt::entity e : scene.View<RelationshipComponent>())
        {
            if (scene.GetComponent<RelationshipComponent>(e).Parent == entt::null)
            {
                DrawNode(Entity{e, &scene});
            }
        }

        ImVec2 available = ImGui::GetContentRegionAvail();
        if (available.x > 0 && available.y > 0)
        {
            ImGui::InvisibleButton("##RootDropTarget", available);

            if (ImGui::IsItemClicked(ImGuiMouseButton_Left))
                m_SelectedEntity = entt::null;

            if (ImGui::BeginDragDropTarget())
            {
                if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("Entity Node"))
                {
                    entt::entity e = *static_cast<const entt::entity*>(payload->Data);
                    Entity{e, &scene}.SetParent(Entity{entt::null, &scene});
                }

                if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("Asset"))
                {
                    auto* asset = static_cast<AssetDragDropPayload*>(payload->Data);
                    if (asset->Type == AssetType::Mesh)
                    {
                        ResourceHandle meshHandle = AssetManager::GetResource(asset->Handle);
                        auto* mesh = reinterpret_cast<Mesh*>(ResourceManager::ToRaw(meshHandle));
                        ASSERT(mesh->IsLoaded(), "Mesh must be loaded");

                        Entity meshEntity = m_App->GetScene().CreateEntity("mesh");
                        meshEntity.AddComponent<TransformComponent>();

                        for (U32 i = 0; i < mesh->SubMeshes.size(); i++)
                        {
                            Entity e = m_App->GetScene().CreateEntity("meshPart" + std::to_string(i));
                            e.SetParent(meshEntity);

                            e.AddComponent<MeshComponent>(
                                    MeshComponent{.Resource = meshHandle, .SubMeshIdx = i, .Material = mesh->SubMeshes[i].Material});
                            e.AddComponent<TransformComponent>();
                        }
                    }
                }

                ImGui::EndDragDropTarget();
            }
        }

        ImGui::End();

        ImGui::Begin("Components");

        if (m_SelectedEntity != entt::null)
        {
            Entity entity{m_SelectedEntity, &m_App->GetScene()};

            if (entity.HasComponent<IDComponent>())
            {
                auto& idc = entity.GetComponent<IDComponent>();
                char buf[256]{};
                strcpy_s(buf, idc.Name.data());
                if (ImGui::InputText("Name", buf, sizeof(buf)))
                {
                    USize len = strlen(buf) + 1;
                    idc.Name.resize(len);
                    strcpy_s(idc.Name.data(), len, buf);
                }

                ImGui::Checkbox("Enabled", &idc.Enabled);
            }

            if (entity.HasComponent<TransformComponent>())
            {
                ImGui::Separator();
                ImGui::Text("Transform");
                ImGui::NewLine();

                auto& tc = entity.GetComponent<TransformComponent>();
                ImGui::InputFloat3("Position", Math::ValuePtr(tc.Position));

                Math::Vec3 rotation = Math::Degrees(tc.Rotation);
                if (ImGui::InputFloat3("Rotation", Math::ValuePtr(rotation)))
                    tc.Rotation = Math::Radians(rotation);

                ImGui::InputFloat3("Scale", Math::ValuePtr(tc.Scale));
            }

            if (entity.HasComponent<LightComponent>())
            {
                ImGui::Separator();

                auto& lc = entity.GetComponent<LightComponent>();
                switch (lc.Type.X)
                {
                    case LightComponent::Directional:
                        ImGui::Text("Directional Light");
                        break;
                    case LightComponent::Point:
                        ImGui::Text("Point Light");
                        break;
                    case LightComponent::Spot:
                        ImGui::Text("Spot Light");
                        break;
                    default:;
                }
                ImGui::NewLine();

                if (lc.Type.X == LightComponent::Point || lc.Type.X == LightComponent::Spot)
                    ImGui::InputFloat3("Position", Math::ValuePtr(lc.Position));

                if (lc.Type.X == LightComponent::Directional || lc.Type.X == LightComponent::Spot)
                    ImGui::InputFloat3("Direction", Math::ValuePtr(lc.Direction));

                ImGui::InputFloat3("Color", Math::ValuePtr(lc.Color));

                ImGui::InputFloat("Strength", &lc.Strength);

                if (lc.Type.X == LightComponent::Point || lc.Type.X == LightComponent::Spot)
                    ImGui::InputFloat("Range", &lc.Range);

                if (lc.Type.X == LightComponent::Spot)
                {
                    float innerCos = Math::Degrees(Math::Acos(lc.InnerCos));

                    if (ImGui::InputFloat("InnerCos", &innerCos))
                        lc.InnerCos = Math::Cos(Math::Radians(innerCos));

                    float outerCos = Math::Degrees(Math::Acos(lc.OuterCos));
                    if (ImGui::InputFloat("OuterCos", &outerCos))
                        lc.OuterCos = Math::Cos(Math::Radians(outerCos));
                }

                const char* lightTypes[] = {"Directional", "Point", "Spot"};
                int current = lc.Type.X - 1;
                if (ImGui::Combo("Type", &current, lightTypes, IM_ARRAYSIZE(lightTypes)))
                {
                    lc.Type.X = current + 1;
                }
            }
        }

        ImGui::End();
    }

    void SceneHierarchyPanel::DrawNode(const Entity& entity)
    {
        ImGuiTreeNodeFlags flags =
                ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_OpenOnDoubleClick | ImGuiTreeNodeFlags_SpanAvailWidth;

        if (entity.GetEntity() == m_SelectedEntity)
            flags |= ImGuiTreeNodeFlags_Selected;

        if (entity.GetComponent<RelationshipComponent>().Children.empty())
            flags |= ImGuiTreeNodeFlags_Leaf;

        std::string idStr = std::to_string(entity.GetComponent<IDComponent>().UUID);
        ImGui::PushID(idStr.c_str());

        bool opened = ImGui::TreeNodeEx(entity.GetComponent<IDComponent>().Name.c_str(), flags);

        if (ImGui::BeginDragDropSource())
        {
            entt::entity e = entity.GetEntity();
            ImGui::SetDragDropPayload("Entity Node", &e, sizeof(e));

            ImGui::EndDragDropSource();
        }

        if (ImGui::BeginDragDropTarget())
        {
            if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("Entity Node"))
            {
                entt::entity e = *static_cast<entt::entity*>(payload->Data);
                m_PendingParent = entity.GetEntity();
                m_PendingChild = e;
            }

            if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("Asset"))
            {
                auto* asset = static_cast<AssetDragDropPayload*>(payload->Data);
                if (asset->Type == AssetType::Mesh)
                {
                    ResourceHandle meshHandle = AssetManager::GetResource(asset->Handle);
                    auto* mesh = reinterpret_cast<Mesh*>(ResourceManager::ToRaw(meshHandle));
                    ASSERT(mesh->IsLoaded(), "Mesh must be loaded");

                    Entity meshEntity = m_App->GetScene().CreateEntity("mesh");
                    meshEntity.AddComponent<TransformComponent>();
                    meshEntity.SetParent(entity);

                    for (U32 i = 0; i < mesh->SubMeshes.size(); i++)
                    {
                        Entity e = m_App->GetScene().CreateEntity("meshPart" + std::to_string(i));
                        e.SetParent(meshEntity);

                        e.AddComponent<MeshComponent>(
                                MeshComponent{.Resource = meshHandle, .SubMeshIdx = i, .Material = mesh->SubMeshes[i].Material});
                        e.AddComponent<TransformComponent>();
                    }
                }
            }

            ImGui::EndDragDropTarget();
        }

        if (ImGui::IsItemClicked() && !ImGui::IsItemToggledOpen())
        {
            m_SelectedEntity = entity.GetEntity();
        }

        if (opened)
        {
            for (auto e : entity.GetComponent<RelationshipComponent>().Children)
                DrawNode(Entity{e, &m_App->GetScene()});

            ImGui::TreePop();
        }

        ImGui::PopID();
    }
} // namespace Mango::Editor
