#include "Scene.hpp"

#include "Mango/Scene/Entity.hpp"

namespace Mango {
    Entity Scene::CreateEntity() { return {this}; }
} // namespace Mango
