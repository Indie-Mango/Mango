export module Mango.Scene:Component;
import Mango.Core;
import Mango.External;
import std;

export namespace Mango {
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
        Math::Vec3 Position{0.0f};
        Math::Vec3 Rotation{0.0f};
        Math::Vec3 Scale{1.0f};

        Math::Mat4 GetTransform() const
        {
            return Math::Translate(Position) * Math::ToMat4(Math::FromEuler(Rotation)) * Math::Scale(Scale);
        }
    };
} // namespace Mango
