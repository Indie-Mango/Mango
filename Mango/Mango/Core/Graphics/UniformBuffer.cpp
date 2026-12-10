module;
#include "Mango/Core/Debug/Profile.hpp"

module Mango.Core;
#if MANGO_USE_VULKAN
import Mango.Driver.Vulkan;
#endif
import std;

namespace Mango {
    Shared<UniformBuffer> UniformBuffer::Create(USize size)
    {
        MANGO_PROFILE_SCOPE()

#if MANGO_USE_VULKAN
        return Shared<Driver::Vulkan::VkUniformBuffer>::Create(size);
#endif
    }
} // namespace Mango
