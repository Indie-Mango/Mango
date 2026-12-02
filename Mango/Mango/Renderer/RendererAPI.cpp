#include "RendererAPI.hpp"

#if MANGO_USE_VULKAN
#include "Driver/Vulkan/Renderer/VkRendererAPI.hpp"
#endif

namespace Mango {
    void RendererAPI::Init( Window* window)
    {
#if MANGO_USE_VULKAN
        Driver::Vulkan::VkRendererAPI::Init( window);
#endif
    }

    void RendererAPI::Shutdown()
    {
#if MANGO_USE_VULKAN
        Driver::Vulkan::VkRendererAPI::Shutdown();
#endif
    }

    bool RendererAPI::BeginFrame()
    {
#if MANGO_USE_VULKAN
        return Driver::Vulkan::VkRendererAPI::BeginFrame();
#endif
    }

    void RendererAPI::EndFrame()
    {
#if MANGO_USE_VULKAN
        Driver::Vulkan::VkRendererAPI::EndFrame();
#endif
    }

    void RendererAPI::DrawIndexed(U32 indexCount)
    {
#if MANGO_USE_VULKAN
        Driver::Vulkan::VkRendererAPI::DrawIndexed(indexCount);
#endif
    }

    void RendererAPI::SetVertexBuffer(const Shared<VertexBuffer>& vertexBuffer)
    {
#if MANGO_USE_VULKAN
        Driver::Vulkan::VkRendererAPI::SetVertexBuffer(vertexBuffer);
#endif
    }

    void RendererAPI::SetIndexBuffer(const Shared<IndexBuffer>& indexBuffer)
    {
#if MANGO_USE_VULKAN
        Driver::Vulkan::VkRendererAPI::SetIndexBuffer(indexBuffer);
#endif
    }

    void RendererAPI::SetPipeline(U64 pipeline)
    {
#if MANGO_USE_VULKAN
        Driver::Vulkan::VkRendererAPI::SetPipeline(pipeline);
#endif
    }

    void RendererAPI::WaitIdle()
    {
#if MANGO_USE_VULKAN
        Driver::Vulkan::VkRendererAPI::WaitIdle();
#endif
    }

    void RendererAPI::OnWindowResize(const Window* window)
    {
#if MANGO_USE_VULKAN
        Driver::Vulkan::VkRendererAPI::OnWindowResize(window);
#endif
    }
} // namespace Mango
