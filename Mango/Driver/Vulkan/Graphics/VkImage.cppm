module;
#include <imgui_impl_vulkan.h>
#include <vulkan/vulkan.hpp>

export module Mango.Driver.Vulkan:Graphics.VkImage;
import Mango.Core;
import std;

export namespace Mango::Driver::Vulkan {

    class VkImage : public Image
    {
    public:
        VkImage(U32 width, U32 height, ImageFormat format, ImageType type, ImageUsage usage, const void* data);
        ~VkImage() override;

        VkImage(const VkImage&) = delete;
        VkImage& operator=(const VkImage&) = delete;

        VkImage(VkImage&&) = delete;
        VkImage& operator=(VkImage&&) = delete;

        void Resize(U32 width, U32 height) override;
        void SetData(const void* data) override;

        void RegisterToImGui() override
        {
            if (m_RegisteredToImGui)
                return;

            m_ImGuiTextureID = reinterpret_cast<ImTextureID>(
                    ImGui_ImplVulkan_AddTexture(m_Sampler, m_View, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL));
            m_RegisteredToImGui = true;
        }

        void UnRegisterFromImGui() override
        {
            if (!m_RegisteredToImGui)
                return;

            ImGui_ImplVulkan_RemoveTexture(reinterpret_cast<VkDescriptorSet>(m_ImGuiTextureID));
            m_ImGuiTextureID = 0;
            m_RegisteredToImGui = false;
        }

        vk::Image GetImage() const { return m_Image; }
        vk::ImageView GetView() const { return m_View; }
        vk::Sampler GetSampler() const { return m_Sampler; }
        vk::Format GetVkFormat() const { return m_VkFormat; }

        void TransitionLayout(vk::CommandBuffer commandBuffer, vk::ImageLayout from, vk::ImageLayout to,
                              vk::PipelineStageFlags2 srcStage, vk::PipelineStageFlags2 dstStage, vk::AccessFlags2 srcAccess,
                              vk::AccessFlags2 dstAccess) const;

    private:
        void Allocate();
        void Free();

        void CreateSampler();

        USize GetDataSize() const;
        bool IsFormatSupported() const;

    private:
        vk::Image m_Image{};
        vk::DeviceMemory m_Memory{};
        vk::ImageView m_View{};
        vk::Sampler m_Sampler{};

        ImageUsage m_Usage;
        vk::ImageUsageFlags m_VkUsage{};
        vk::Format m_VkFormat = vk::Format::eUndefined;
        vk::ImageAspectFlags m_Aspect{};
    };
} // namespace Mango::Driver::Vulkan
