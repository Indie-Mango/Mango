#include "VertexBuffer.hpp"

#include "Driver/Vulkan/Graphics/VkVertexBuffer.hpp"
#include "Mango/Core/Core.hpp"
#include "Mango/Debug/Profile.hpp"
#include "Mango/Renderer/Renderer.hpp"

namespace Mango {
    Shared<VertexBuffer> VertexBuffer::Create(const VertexBufferLayout& layout, U32 vertexCount, const void* data)
    {
        MANGO_PROFILE_SCOPE()

#if MANGO_USE_VULKAN
        return Shared<Driver::Vulkan::VkVertexBuffer>::Create(layout, vertexCount, data);
#endif
    }
} // namespace Mango
