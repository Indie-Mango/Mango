module;
#include "Mango/Core/Macro/Macro.hpp"

export module Mango.Scene:Entity;
import Mango.Core;
import Mango.External;
import :Scene;
import :Component;
import std;

export namespace Mango {
    class Entity
    {
    public:
        Entity(entt::entity entity, Scene* scene) : m_Entity(entity), m_Scene(scene) {}
        ~Entity() = default;

        Entity(const Entity& other) = default;
        Entity& operator=(const Entity& other) = default;

        Entity(Entity&& other) = default;
        Entity& operator=(Entity&& other) noexcept
        {
            if (this == &other)
                return *this;

            Destroy();

            std::swap(m_Entity, other.m_Entity);
            std::swap(m_Scene, other.m_Scene);

            return *this;
        }

        template<typename... Types>
        bool HasComponent() const
        {
            return m_Scene->m_Registry.all_of<Types...>(m_Entity);
        }

        template<typename... Types>
        bool HasAnyComponent() const
        {
            return m_Scene->m_Registry.any_of<Types...>(m_Entity);
        }

        template<typename T, typename... Args>
        T& AddComponent(Args&&... args)
        {
            ASSERT(!HasComponent<T>(), "Must not have component to add it");
            return m_Scene->m_Registry.emplace<T>(m_Entity, std::forward<Args>(args)...);
        }

        template<typename T, typename... Args>
        T& GetOrAddComponent(Args&&... args)
        {
            return m_Scene->m_Registry.get_or_emplace<T>(m_Entity, std::forward<Args>(args)...);
        }

        template<typename T>
        void RemoveComponent() const
        {
            ASSERT(HasComponent<T>(), "Must have component to remove it");
            m_Scene->m_Registry.remove<T>(m_Entity);
        }

        template<typename... Types>
        decltype(auto) GetComponent() const
        {
            ASSERT(HasComponent<Types...>(), "Must have component to operate on it");
            return m_Scene->m_Registry.get<Types...>(m_Entity);
        }

        void SetParent(const Entity& parent) const
        {
            for (auto current = parent.m_Entity; current != entt::null;
                 current = m_Scene->m_Registry.get<RelationshipComponent>(current).Parent)
            {
                if (current == m_Entity)
                    return;
            }

            auto& relationship = GetComponent<RelationshipComponent>();

            if (relationship.Parent == parent.m_Entity)
                return;

            if (relationship.Parent != entt::null)
            {
                auto& children = m_Scene->m_Registry.get<RelationshipComponent>(relationship.Parent).Children;
                std::erase(children, m_Entity);
            }

            relationship.Parent = parent.m_Entity;

            if (parent.m_Entity != entt::null)
            {
                parent.GetComponent<RelationshipComponent>().Children.push_back(m_Entity);
            }
        }

        bool Valid() const { return m_Scene->IsValidEntity(*this); }

        entt::entity GetEntity() const { return m_Entity; }

    private:
        Entity(Scene* scene) : m_Scene(scene) { m_Entity = m_Scene->m_Registry.create(); }

        void Destroy()
        {
            m_Entity = entt::null;
            m_Scene = nullptr;
        }

    private:
        entt::entity m_Entity = entt::null;
        Scene* m_Scene = nullptr;

        friend class Scene;
    };
} // namespace Mango
