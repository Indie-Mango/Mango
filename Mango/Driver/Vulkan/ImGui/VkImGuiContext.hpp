#pragma once
#include "Driver/Vulkan/Renderer/VkRendererAPI.hpp"
#include "Mango/ImGui/ImGuiContext.hpp"

namespace Mango::Driver::Vulkan {
    class VkImGuiContext : public ImGuiContext
    {
    public:
        VkImGuiContext(const Window* window);
        ~VkImGuiContext() override;

        VkImGuiContext(const VkImGuiContext&) = delete;
        VkImGuiContext& operator=(const VkImGuiContext&) = delete;

        VkImGuiContext(VkImGuiContext&&) = delete;
        VkImGuiContext& operator=(VkImGuiContext&&) = delete;

        void BeginFrame() override;
        void EndFrame() override;

    private:
        VkDescriptorPool m_DescriptorPool = VK_NULL_HANDLE;
    };
} // namespace Mango::Driver::Vulkan
