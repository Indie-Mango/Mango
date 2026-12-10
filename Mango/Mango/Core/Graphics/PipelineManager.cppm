module;
#include "Mango/Core/Macro/Macro.hpp"

export module Mango.Core:Graphics.PipelineManager;
import :Graphics.Pipeline;
import :IO.Logger;
import :Common;
import std;
import :Memory.Smart;

export namespace Mango {
    class PipelineManager
    {
    public:
        PipelineManager(const PipelineManager& other) = delete;
        PipelineManager& operator=(const PipelineManager& other) = delete;

        PipelineManager(PipelineManager&& other) = delete;
        PipelineManager& operator=(PipelineManager&& other) = delete;

        static void Init() { s_Instance = new PipelineManager; }
        static void Shutdown() { delete s_Instance; }

        template<typename... Args>
        static PipelineHandle CreatePipeline(Args&&... args)
        {
            ASSERT(s_Instance->m_CurrentHandle < std::numeric_limits<U64>::max(), "Cannot have 2^64 pipelines");

            s_Instance->m_Pipelines.emplace(s_Instance->m_CurrentHandle, Pipeline::Create(std::forward<Args>(args)...));

            return s_Instance->m_CurrentHandle++;
        }

        static void Release(PipelineHandle handle)
        {
            if (auto it = s_Instance->m_Pipelines.find(handle); it != s_Instance->m_Pipelines.end())
            {
                s_Instance->m_Pipelines.erase(it);
            }
        }

        static bool IsValid(PipelineHandle handle) { return s_Instance->m_Pipelines.contains(handle); }

        static Pipeline* ToRaw(PipelineHandle handle)
        {
            ASSERT(IsValid(handle), "Handle must be valid");

            return s_Instance->m_Pipelines.at(handle).Raw();
        }

    private:
        PipelineManager() = default;
        ~PipelineManager() = default;

    private:
        inline static PipelineManager* s_Instance = nullptr;

        std::map<PipelineHandle, Shared<Pipeline>> m_Pipelines;
        PipelineHandle m_CurrentHandle = 1;
    };
} // namespace Mango
