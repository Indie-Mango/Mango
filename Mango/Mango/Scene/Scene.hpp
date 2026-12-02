#pragma once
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

        Entity CreateEntity();

        template<typename T>
        entt::view<T> View()
        {
            return m_Registry.view<T>();
        }
        
        template<typename T>
        entt::storage<T> Storage()
        {
            return m_Registry.storage<T>();
        }

    private:
        entt::registry m_Registry;

        friend class Entity;
    };
} // namespace Mango
