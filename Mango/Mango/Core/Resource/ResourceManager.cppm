module;
#include "Mango/Core/Macro/Macro.hpp"

export module Mango.Core:Resource.ResourceManager;
import :Common;
import :IO.Logger;
import :Memory.Smart;
import :Resource.Resource;
import :IO.Filesystem;
import std;

export namespace Mango {
    class ResourceManager
    {
    public:
        ResourceManager(const ResourceManager& other) = delete;
        ResourceManager& operator=(const ResourceManager& other) = delete;

        ResourceManager(ResourceManager&& other) = delete;
        ResourceManager& operator=(ResourceManager&& other) = delete;

        static void Init() { s_Instance = new ResourceManager; }

        static void Shutdown() { delete s_Instance; }

        template<typename T, typename... Args>
        static ResourceHandle CreateResource(Args&&... args)
        {
            s_Instance->m_Resources.emplace(s_Instance->m_CurrentHandle, Unique<T>::Create(std::forward<Args>(args)...));

            return s_Instance->m_CurrentHandle++;
        }

        static void Release(ResourceHandle handle)
        {
            if (auto it = s_Instance->m_Resources.find(handle); it != s_Instance->m_Resources.end())
            {
                UnloadResource(handle);
                s_Instance->m_Resources.erase(it);
            }
        }

        static bool IsValid(ResourceHandle handle) { return s_Instance->m_Resources.contains(handle); }

        static Resource* ToRaw(ResourceHandle handle)
        {
            ASSERT(IsValid(handle), "Handle must be valid");

            return s_Instance->m_Resources.at(handle).Raw();
        }

        static bool LoadResource(ResourceHandle handle)
        {
            Resource* r = s_Instance->ToRaw(handle);

            if (r->IsLoaded())
                r->Unload();

            return r->Load();
        }

        static void UnloadResource(ResourceHandle handle)
        {
            Resource* r = s_Instance->ToRaw(handle);

            if (r->IsLoaded())
                r->Unload();
        }

        static bool IsResourceLoaded(ResourceHandle handle) { return s_Instance->ToRaw(handle)->IsLoaded(); }

        static const File& GetSource(ResourceHandle handle) { return s_Instance->ToRaw(handle)->File; }

        static void SetSource(ResourceHandle handle, const Path& src)
        {
            Resource* r = s_Instance->ToRaw(handle);

            if (r->IsLoaded())
                r->Unload();

            r->File = File{src, FileMode::Read};
        }

    private:
        ResourceManager() = default;
        ~ResourceManager() = default;

    private:
        inline static ResourceManager* s_Instance = nullptr;

        std::map<ResourceHandle, Unique<Resource>> m_Resources;
        ResourceHandle m_CurrentHandle = 1;
    };
} // namespace Mango
