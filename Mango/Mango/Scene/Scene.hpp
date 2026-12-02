#pragma once
#include "Mango/Common/CommonTypes.hpp"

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
        void DestroyEntity(const Entity& entity);
        
        bool IsValidEntity(const Entity& entity) const;

        template<typename T>
        decltype(auto) View()
        {
            return m_Registry.view<T>();
        }
        
        template<typename T>
        decltype(auto) Storage()
        {
            return m_Registry.storage<T>();
        }

    private:
        entt::registry m_Registry;

        friend class Entity;
    };
} // namespace Mango
