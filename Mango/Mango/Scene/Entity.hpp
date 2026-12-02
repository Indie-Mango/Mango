#pragma once
#include "Mango/Core/Core.hpp"
#include "Mango/Scene/Scene.hpp"

#include <entt/entt.hpp>

namespace Mango {
    class Entity
    {
    public:
        ~Entity()
        {
            if (m_Scene)
                Destroy();
        }

        Entity(const Entity& other) = delete;
        Entity& operator=(const Entity& other) = delete;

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
            return m_Scene->m_Registry.emplace<T>(m_Entity, std::forward<T>(args)...);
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

    private:
        Entity(Scene* scene) : m_Scene(scene) { m_Entity = m_Scene->m_Registry.create(); }

        void Destroy()
        {
            if (m_Scene->IsValidEntity(*this))
            {
                m_Scene->DestroyEntity(*this);
                m_Entity = entt::null;
                m_Scene = nullptr;
            }
        }

    private:
        entt::entity m_Entity = entt::null;
        Scene* m_Scene = nullptr;

        friend class Scene;
    };
} // namespace Mango
