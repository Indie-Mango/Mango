module;
#include "Mango/Core/Macro/Macro.hpp"

export module Mango.Core:Graphics.MaterialManager;
import :Graphics.Material;
import :IO.Logger;
import :Common;
import std;
import :Graphics.UniformBuffer;
import :Graphics.Texture;
import :Memory.Smart;

export namespace Mango {
    class MaterialManager
    {
    public:
        MaterialManager(const MaterialManager& other) = delete;
        MaterialManager& operator=(const MaterialManager& other) = delete;

        MaterialManager(MaterialManager&& other) = delete;
        MaterialManager& operator=(MaterialManager&& other) = delete;

        static void Init() { s_Instance = new MaterialManager; }

        static void Shutdown() { delete s_Instance; }

        template<typename... Args>
        static MaterialHandle CreateMaterial(Args&&... args)
        {
            ASSERT(s_Instance->m_CurrentHandle < std::numeric_limits<U64>::max(), "Cannot have 2^64 materials");

            s_Instance->m_Materials.emplace(s_Instance->m_CurrentHandle, Material::Create(std::forward<Args>(args)...));

            return s_Instance->m_CurrentHandle++;
        }

        static void Release(MaterialHandle handle)
        {
            if (auto it = s_Instance->m_Materials.find(handle); it != s_Instance->m_Materials.end())
            {
                s_Instance->m_Materials.erase(it);
            }
        }

        static bool IsValid(MaterialHandle handle) { return s_Instance->m_Materials.contains(handle); }

        static Material* ToRaw(MaterialHandle handle)
        {
            ASSERT(IsValid(handle), "Handle must be valid");

            return s_Instance->m_Materials.at(handle).Raw();
        }

        static Shared<UniformBuffer>& GetUniformBuffer(MaterialHandle handle, U32 set, U32 binding)
        {
            return ToRaw(handle)->GetUniformBuffer(set, binding);
        }

        static void SetUniformBuffer(MaterialHandle handle, U32 set, U32 binding, const Shared<UniformBuffer>& buffer)
        {
            ToRaw(handle)->SetUniformBuffer(set, binding, buffer);
        }

        static Texture& GetTexture(MaterialHandle handle, U32 set, U32 binding) { return ToRaw(handle)->GetTexture(set, binding); }

        static void SetTexture(MaterialHandle handle, U32 set, U32 binding, const Texture& texture)
        {
            ToRaw(handle)->SetTexture(set, binding, texture);
        }

        static void UpdateMaterials()
        {
            for (auto& m : s_Instance->m_Materials | std::views::values)
            {
                m->Update();
            }
        }

        static void Bind(MaterialHandle handle) { ToRaw(handle)->Bind(); }

    private:
        MaterialManager() = default;
        ~MaterialManager() = default;

    private:
        inline static MaterialManager* s_Instance = nullptr;

        std::map<MaterialHandle, Shared<Material>> m_Materials;
        U64 m_CurrentHandle = 1;
    };
} // namespace Mango
