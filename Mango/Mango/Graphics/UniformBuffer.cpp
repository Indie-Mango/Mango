#include "UniformBuffer.hpp"

#include "Driver/Vulkan/Graphics/VkUniformBuffer.hpp"
#include "Mango/Core/Core.hpp"
#include "Mango/Debug/Profile.hpp"
#include "Mango/Renderer/Renderer.hpp"

namespace Mango {
    Shared<UniformBuffer> UniformBuffer::Create(USize size)
    {
        MANGO_PROFILE_SCOPE()

#if MANGO_USE_VULKAN
        return Shared<Driver::Vulkan::VkUniformBuffer>::Create(size);
#endif
    }
} // namespace Mango
