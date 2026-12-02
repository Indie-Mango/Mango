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

        return e;
    }

    void Scene::DestroyEntity(const Entity& entity) { m_Registry.destroy(entity.m_Entity); }

    bool Scene::IsValidEntity(const Entity& entity) const { return m_Registry.valid(entity.m_Entity); }
} // namespace Mango
