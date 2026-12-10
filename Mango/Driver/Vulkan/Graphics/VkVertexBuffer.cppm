module;
#include <vulkan/vulkan.hpp>

export module Mango.Driver.Vulkan:Graphics.VkVertexBuffer;
import Mango.Core;
import std;

export namespace Mango::Driver::Vulkan {

    class VkVertexBuffer : public VertexBuffer
    {
    public:
        VkVertexBuffer(const VertexBufferLayout& layout, U32 vertexCount,  const void* data);
        ~VkVertexBuffer() override;

        VkVertexBuffer(const VkVertexBuffer&) = delete;
        VkVertexBuffer& operator=(const VkVertexBuffer&) = delete;

        VkVertexBuffer(VkVertexBuffer&&) = delete;
        VkVertexBuffer& operator=(VkVertexBuffer&&) = delete;

        void SetData(const void* data) override;

        vk::Buffer GetBuffer() const { return m_Buffer; }

    private:
        void Allocate();

    private:
        vk::Buffer m_Buffer{};
        vk::DeviceMemory m_Memory{};

        vk::Buffer m_StagingBuffer{};
        vk::DeviceMemory m_StagingBufferMemory{};
    };
} // namespace Mango::Driver::Vulkan
