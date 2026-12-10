#pragma once
#include "Mango/Common/CommonTypes.hpp"
#include "Mango/Math/Math.hpp"

#include <entt/entt.hpp>

namespace Mango {
    class Entity;

    class Scene
    {
    public:
        Scene() = default;
        ~Scene() = default;

        Scene(const Scene& other) = delete;
        Scene& operator=(const Scene& other) = delete;

        Scene(Scene&& other) = delete;
        Scene& operator=(Scene&& other) = delete;

        Entity CreateEntity(std::string name = "", UUID id = 0);
        void DestroyEntity(entt::entity entity);

        bool IsValidEntity(const Entity& entity) const;

        template<typename... Types>
        decltype(auto) View()
        {
            return m_Registry.view<Types...>();
        }

        template<typename T>
        decltype(auto) Storage()
        {
            return m_Registry.storage<T>();
        }

        template<typename T>
        decltype(auto) GetComponent(entt::entity entity)
        {
            return m_Registry.get<T>(entity);
        }

        glm::mat4 GetWorldTransform(entt::entity entity);

    private:
        void RecurseDestroy(entt::entity entity);

    private:
        entt::registry m_Registry;

        friend class Entity;
    };
} // namespace Mango
