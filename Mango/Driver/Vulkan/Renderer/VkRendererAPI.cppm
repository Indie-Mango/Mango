module;
#include <vector>
#include <vulkan/vulkan.hpp>

export module Mango.Driver.Vulkan:Renderer.VkRendererAPI;
import Mango.Core;
import :VkSwapchain;
import std;

export namespace Mango::Driver::Vulkan {
    class VkRendererAPI
    {
    public:
        VkRendererAPI() = delete;
        ~VkRendererAPI() = delete;

        VkRendererAPI(const VkRendererAPI&) = delete;
        VkRendererAPI& operator=(const VkRendererAPI&) = delete;

        VkRendererAPI(VkRendererAPI&&) = delete;
        VkRendererAPI& operator=(VkRendererAPI&&) = delete;

        static void Init(Window* window);
        static void Shutdown();

        static bool BeginFrame();
        static void EndFrame();

        static void BeginImGuiRendering();

        static void DrawIndexed(U32 indexCount);

        static void SetVertexBuffer(const Shared<VertexBuffer>& vertexBuffer, U32 binding);
        static void SetIndexBuffer(const Shared<IndexBuffer>& indexBuffer);
        static void SetPipeline(PipelineHandle pipeline);

        static void WaitIdle();

        static void SetAutoPresent(bool present);

        static std::vector<vk::DescriptorSet> AllocateDescriptorSet(const std::vector<vk::DescriptorSetLayout>& layouts);

        static void SubmitTransfer();
        static void WaitForTransfer();

        static void ResizeTarget(U32 width, U32 height);

        static vk::Instance GetInstance();
        static vk::PhysicalDevice GetPhysicalDevice();
        static vk::Device GetDevice();

        static VkSwapchain* GetSwapchain();

        static U32 GetGraphicsQueueFamilyIdx();
        static vk::Queue GetGraphicsQueue();
        static vk::CommandBuffer GetGraphicsCommandBufferRaw();

        static U32 GetTransferQueueFamilyIdx();
        static vk::Queue GetTransferQueue();
        static vk::CommandBuffer GetTransferCommandBufferRaw();

        static vk::SurfaceFormatKHR GetSurfaceFormat();
        static vk::Format GetDepthFormat();

        static Shared<Image>& GetTargetImage();
    };
} // namespace Mango::Driver::Vulkan
