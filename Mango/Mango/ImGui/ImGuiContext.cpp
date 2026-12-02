#include "ImGuiContext.hpp"

#include "Driver/Vulkan/ImGui/VkImGuiContext.hpp"
#include "Mango/Core/Logger.hpp"
#include "Mango/Debug/Profile.hpp"
#include "Mango/Renderer/Renderer.hpp"

namespace Mango {
    ImGuiContext* ImGuiContext::Create(Window* window)
    {
        MANGO_PROFILE_SCOPE()

#if MANGO_USE_VULKAN
        return new Driver::Vulkan::VkImGuiContext(window);
#endif
    }
} // namespace Mango
