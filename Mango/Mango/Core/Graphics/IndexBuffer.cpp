module;
#include "Mango/Core/Debug/Profile.hpp"

module Mango.Core;
#if MANGO_USE_VULKAN
import Mango.Driver.Vulkan;
#endif
import std;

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
