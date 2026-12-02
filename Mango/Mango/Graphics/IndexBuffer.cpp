#include "IndexBuffer.hpp"

#include "Driver/Vulkan/Graphics/VkIndexBuffer.hpp"
#include "Driver/Vulkan/VkUtils.hpp"
#include "Mango/Core/Core.hpp"
#include "Mango/Debug/Profile.hpp"
#include "Mango/Renderer/Renderer.hpp"

namespace Mango {
    Shared<IndexBuffer> IndexBuffer::Create(const std::vector<U32>& indices)
    {
        MANGO_PROFILE_SCOPE()

#if MANGO_USE_VULKAN
        return Shared<Driver::Vulkan::VkIndexBuffer>::Create(indices);
#endif
    }

    IndexBuffer::IndexBuffer(const std::vector<U32>& indices) :
        m_Size(indices.size() * sizeof(U32)), m_IndexCount(static_cast<U32>(indices.size()))
    {
    }
} // namespace Mango
