module Mango.System;

#if MANGO_USE_VULKAN
import Mango.Driver.Vulkan;
#endif
import std;

import Mango.Core;
import Mango.Scene;
import Mango.Main;

namespace Mango {
    void RendererAPI::Init(Window* window)
    {
#if MANGO_USE_VULKAN
        Driver::Vulkan::VkRendererAPI::Init(window);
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

    void RendererAPI::SetVertexBuffer(const Shared<VertexBuffer>& vertexBuffer, U32 binding)
    {
#if MANGO_USE_VULKAN
        Driver::Vulkan::VkRendererAPI::SetVertexBuffer(vertexBuffer, binding);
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

    void RendererAPI::ResizeTarget(U32 width, U32 height)
    {
#if MANGO_USE_VULKAN
        Driver::Vulkan::VkRendererAPI::ResizeTarget(width, height);
#endif
    }

    void RendererAPI::SetAutoPresent(bool present)
    {
#if MANGO_USE_VULKAN
        Driver::Vulkan::VkRendererAPI::SetAutoPresent(present);
#endif
    }

    Shared<Image>& RendererAPI::GetTargetImage()
    {
#if MANGO_USE_VULKAN
        return Driver::Vulkan::VkRendererAPI::GetTargetImage();
#endif
    }
} // namespace Mango
