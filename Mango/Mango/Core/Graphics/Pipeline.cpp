module;
#include "Mango/Core/Debug/Profile.hpp"

module Mango.Core;
#if MANGO_USE_VULKAN
import Mango.Driver.Vulkan;
#endif
import std;

namespace Mango {
    Shared<Pipeline> Pipeline::Create(const PipelineInfo& pipelineInfo, const File& vertShader, const File& fragShader)
    {
        MANGO_PROFILE_SCOPE()

#if MANGO_USE_VULKAN
        return Shared<Driver::Vulkan::VkPipeline>::Create(pipelineInfo, vertShader, fragShader);
#endif
    }
} // namespace Mango
