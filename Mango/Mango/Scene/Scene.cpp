#include "Scene.hpp"

#include "Component.hpp"
#include "Mango/Core/Random.hpp"
#include "Mango/Scene/Entity.hpp"

namespace Mango {
    Entity Scene::CreateEntity(std::string name, UUID id)
    {
        Entity e{this};

        {
            auto& idc = e.AddComponent<IDComponent>(IDComponent{.Name = std::move(name), .UUID = id});

            if (idc.UUID == 0)
            {
                while (true)
                {
                    id = Random::NewU64();
                    for (auto& c : Storage<IDComponent>())
                        if (c.UUID == id)
                            goto NEXT;

                    idc.UUID = id;
                    break;

                NEXT:
                }
            }
        }

        m_Registry.emplace<RelationshipComponent>(e.m_Entity);

        return e;
    }

    void Scene::DestroyEntity(entt::entity entity)
    {
        if (!m_Registry.valid(entity))
            return;

        Entity{entity, this}.SetParent(Entity{entt::null, this});

        RecurseDestroy(entity);
    }

    bool Scene::IsValidEntity(const Entity& entity) const { return m_Registry.valid(entity.m_Entity); }

    glm::mat4 Scene::GetWorldTransform(entt::entity entity)
    {
        entt::entity parent = m_Registry.get<RelationshipComponent>(entity).Parent;

        if (!m_Registry.any_of<TransformComponent>(entity))
        {
            if (parent == entt::null)
                return glm::mat4{1.0f};

            return GetWorldTransform(parent);
        }

        glm::mat4 local = m_Registry.get<TransformComponent>(entity).GetTransform();

        if (parent == entt::null)
            return local;

        return GetWorldTransform(parent) * local;
    }

    void Scene::RecurseDestroy(entt::entity entity)
    {
        if (!m_Registry.valid(entity))
            return;

        for (auto child : m_Registry.get<RelationshipComponent>(entity).Children)
        {
            RecurseDestroy(child);
        }

        m_Registry.destroy(entity);
    }
} // namespace Mango
