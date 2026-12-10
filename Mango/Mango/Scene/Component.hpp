#pragma once
#include "Mango/Common/CommonTypes.hpp"
#include "Mango/Math/Math.hpp"

#include <entt/entt.hpp>

#include <string>

namespace Mango {
    struct IDComponent
    {
        std::string Name;
        UUID UUID = 0;
        
        bool Enabled = true;
    };

    struct RelationshipComponent
    {
        std::vector<entt::entity> Children;
        entt::entity Parent = entt::null;
    };

    struct TransformComponent
    {
        glm::vec3 Position{0.0f};
        glm::vec3 Rotation{0.0f};
        glm::vec3 Scale{1.0f};

        glm::mat4 GetTransform() const
        {
            return glm::translate(glm::mat4(1.0f), Position) * glm::toMat4(glm::quat(Rotation)) * glm::scale(glm::mat4(1.0f), Scale);
        }
    };
} // namespace Mango
