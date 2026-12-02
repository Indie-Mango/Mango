#include "Pipeline.hpp"

#include "Driver/Vulkan/Pipeline/VkPipeline.hpp"
#include "Mango/Debug/Profile.hpp"
#include "Mango/Renderer/Renderer.hpp"

namespace Mango {
    Shared<Pipeline> Pipeline::Create(const PipelineInfo& pipelineInfo, const File& vertShader, const File& fragShader)
    {
        MANGO_PROFILE_SCOPE()

#if MANGO_USE_VULKAN
        return Shared<Driver::Vulkan::VkPipeline>::Create(pipelineInfo, vertShader, fragShader);
#endif
    }
} // namespace Mango
