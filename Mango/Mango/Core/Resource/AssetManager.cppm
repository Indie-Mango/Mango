module;

#include <entt/entt.hpp>

export module Mango.Core:Resource.AssetManager;
import :Common;
import :IO.Filesystem;
import :Utils.Random;
import :Resource.ResourceManager;
import :Resource.Resource;
import std;

export namespace Mango {
    struct Asset
    {
        ResourceHandle Resource = 0;
    };

    struct AssetID
    {
        AssetHandle Handle = 0;
    };

    class AssetManager // TODO: LoadFromSource (loads with old assetHandles)
    {
    public:
        AssetManager() = delete;
        ~AssetManager() = delete;

        AssetManager(const AssetManager& other) = delete;
        AssetManager& operator=(const AssetManager& other) = delete;

        AssetManager(AssetManager&& other) = delete;
        AssetManager& operator=(AssetManager&& other) = delete;

        static AssetHandle GetOrCreate(const Path& path)
        {
            for (auto e : s_Registry.view<Asset>())
            {
                auto asset = s_Registry.get<Asset>(e);

                if (!ResourceManager::IsValid(asset.Resource))
                    continue;

                if (ResourceManager::GetSource(asset.Resource).GetPath() == path)
                {
                    return s_Registry.get<AssetID>(e).Handle;
                }
            }

            entt::entity e = s_Registry.create();

            ResourceHandle rh = 0;

            if (path.extension().string() == ".gltf")
                rh = ResourceManager::CreateResource<Mesh>(path);

            s_Registry.emplace<Asset>(e, Asset{rh});

            U64 id{};

            while (true)
            {
                id = Random::NewU64();
                for (auto idc : s_Registry.storage<AssetID>())
                    if (idc.Handle == id)
                        goto NEXT;

                break;

            NEXT:
            }

            s_Registry.emplace<AssetID>(e, AssetID{id});
            return id;
        }

        static bool IsValid(AssetHandle handle)
        {
            for (auto e : s_Registry.view<AssetID>())
            {
                if (s_Registry.get<AssetID>(e).Handle == handle && s_Registry.all_of<Asset>(e))
                {
                    return true;
                }
            }

            return false;
        }

        static ResourceHandle GetResource(AssetHandle handle)
        {
            for (auto e : s_Registry.view<AssetID>())
            {
                if (s_Registry.get<AssetID>(e).Handle == handle)
                {
                    return s_Registry.get<Asset>(e).Resource;
                }
            }

            return 0;
        }

    private:
        inline static entt::registry s_Registry;
    };
} // namespace Mango
