module;
#include <vulkan/vulkan.hpp>

export module Mango.Driver.Vulkan:Graphics.VkIndexBuffer;
import Mango.Core;
import std;

export namespace Mango::Driver::Vulkan {

    class VkIndexBuffer : public IndexBuffer
    {
    public:
        VkIndexBuffer(const std::vector<U32>& indices);
        ~VkIndexBuffer() override;

        VkIndexBuffer(const VkIndexBuffer&) = delete;
        VkIndexBuffer& operator=(const VkIndexBuffer&) = delete;

        VkIndexBuffer(VkIndexBuffer&&) = delete;
        VkIndexBuffer& operator=(VkIndexBuffer&&) = delete;

        void SetData(const std::vector<U32>& data) override;

        vk::Buffer GetBuffer() const { return m_Buffer; }

    private:
        vk::Buffer m_Buffer{};
        vk::DeviceMemory m_Memory{};

        vk::Buffer m_StagingBuffer{};
        vk::DeviceMemory m_StagingBufferMemory{};
    };
} // namespace Mango::Driver::Vulkan
