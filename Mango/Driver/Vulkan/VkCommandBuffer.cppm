module;
#include <vulkan/vulkan.hpp>

export module Mango.Driver.Vulkan:VkCommandBuffer;
import Mango.Core;
import std;

export namespace Mango::Driver::Vulkan {
    class VkCommandBuffer
    {
    public:
        VkCommandBuffer() = default;
        VkCommandBuffer(vk::Device d, vk::CommandPool cmdPool);
        ~VkCommandBuffer();

        VkCommandBuffer(const VkCommandBuffer&) = delete;
        VkCommandBuffer& operator=(const VkCommandBuffer&) = delete;

        VkCommandBuffer(VkCommandBuffer&& other) noexcept;

        VkCommandBuffer& operator=(VkCommandBuffer&& other) noexcept;

        void Begin() const;
        void End() const;

        void BeginRendering(vk::ImageView imageView, vk::ImageView depthImageView, vk::Extent2D extent,
                            vk::AttachmentLoadOp loadOp = vk::AttachmentLoadOp::eClear) const;
        void EndRendering() const;

        vk::CommandBuffer Raw() const { return m_Buffer; }

    private:
        vk::Device m_Device = nullptr;
        vk::CommandPool m_CommandPool = nullptr;
        vk::CommandBuffer m_Buffer = nullptr;
    };
} // namespace Mango::Driver::Vulkan
