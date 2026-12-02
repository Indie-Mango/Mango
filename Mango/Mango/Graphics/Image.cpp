#include "Image.hpp"

#include "Driver/Vulkan/Graphics/VkImage.hpp"
#include "Driver/Vulkan/VkUtils.hpp"
#include "Mango/Core/Core.hpp"
#include "Mango/Core/Logger.hpp"
#include "Mango/Debug/Profile.hpp"
#include "Mango/Renderer/Renderer.hpp"

namespace Mango {
    Shared<Image> Image::Create(U32 width, U32 height, ImageFormat format, ImageType type, ImageUsage usage, const void* data)
    {
#if MANGO_USE_VULKAN
        return Shared<Driver::Vulkan::VkImage>::Create(width, height, format, type, usage, data);
#endif
    }

    Image::Image(U32 width, U32 height, ImageFormat format) : m_Width(width), m_Height(height), m_Format(format) {}
} // namespace Mango
