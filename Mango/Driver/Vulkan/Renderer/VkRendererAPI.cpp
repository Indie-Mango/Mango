#include "VkRendererAPI.hpp"

#include "Driver/Vulkan/Graphics/VkImage.hpp"
#include "Driver/Vulkan/Graphics/VkIndexBuffer.hpp"
#include "Driver/Vulkan/Graphics/VkVertexBuffer.hpp"
#include "Driver/Vulkan/Pipeline/VkPipeline.hpp"
#include "Driver/Vulkan/Pipeline/VkShaderCompiler.hpp"
#include "Driver/Vulkan/VkCommandBuffer.hpp"
#include "Driver/Vulkan/VkSwapchain.hpp"
#include "Driver/Vulkan/VkUtils.hpp"
#include "Mango/Base/Event.hpp"
#include "Mango/Base/Window.hpp"
#include "Mango/Core/Core.hpp"
#include "Mango/Core/Logger.hpp"
#include "Mango/Debug/Profile.hpp"
#include "Mango/Graphics/Image.hpp"
#include "Mango/Graphics/PipelineManager.hpp"
#include "Mango/Main/Engine.hpp"

#include <GLFW/glfw3.h>
#include <VkBootstrap.h>
#include <vulkan/vulkan.hpp>

namespace Mango::Driver::Vulkan {
    namespace {
        class VkRendererState
        {
        public:
            vk::Instance Instance;
            vk::DebugUtilsMessengerEXT DebugMessenger;
            vk::SurfaceKHR Surface;
            vk::PhysicalDevice PhysicalDevice;

            vkb::Device VkbDevice;
            vk::Device Device;
            vk::Queue GraphicsQueue;
            vk::Queue PresentQueue;
            vk::Queue TransferQueue;

            vk::CommandPool GraphicsCommandPool;
            VkCommandBuffer GraphicsCommandBuffer;

            vk::CommandPool TransferCommandPool;
            VkCommandBuffer TransferCommandBuffer;

            vk::Fence TransferFence;
            vk::Fence RenderFence;

            vk::DescriptorPool DescriptorPool;

            Unique<VkSwapchain> Swapchain;
            vk::Image CurrentSwapchainImage;

            Shared<Image> DepthImage;
            Shared<Image> TargetImage;

            U32 GraphicsQueueFamilyIdx = ~0;
            U32 PresentQueueFamilyIdx = ~0;
            U32 TransferQueueFamilyIdx = ~0;

            U32 CurrentSwapchainImageIdx = 0;

            bool AutoPresent = true;

        public:
            VkRendererState() = default;
            ~VkRendererState();

            VkRendererState(const VkRendererState&) = delete;
            VkRendererState& operator=(const VkRendererState&) = delete;

            VkRendererState(VkRendererState&&) = delete;
            VkRendererState& operator=(VkRendererState&&) = delete;

            void Init(Window* window);

            bool BeginFrame();
            void EndFrame() const;

            void BeginImGuiRendering() const;

            void DrawIndexed(U32 indexCount) const;

            void SetVertexBuffer(const Shared<VertexBuffer>& vertexBuffer, U32 binding) const;
            void SetIndexBuffer(const Shared<IndexBuffer>& indexBuffer) const;
            void SetPipeline(PipelineHandle pipeline) const;

            void SubmitTransfer() const;
            void WaitForTransfer() const;

            void ResizeTarget(U32 width, U32 height) const;

        private:
            void CopyTargetToSwapchain() const;
            void PrepareTargetForSampling() const;
            void PrepareSwapchainForRendering() const;
        };

        VkRendererState::~VkRendererState()
        {
            MANGO_PROFILE_SCOPE()

            TransferQueueFamilyIdx = ~0;
            PresentQueueFamilyIdx = ~0;
            GraphicsQueueFamilyIdx = ~0;

            TargetImage.Reset();
            DepthImage.Reset();
            Swapchain.Reset();

            Device.destroyDescriptorPool(DescriptorPool);

            Device.destroyFence(RenderFence);
            Device.destroyFence(TransferFence);

            TransferCommandBuffer = VkCommandBuffer{};
            Device.destroyCommandPool(TransferCommandPool);

            GraphicsCommandBuffer = VkCommandBuffer{};
            Device.destroyCommandPool(GraphicsCommandPool);

            Device.destroy();
            Instance.destroySurfaceKHR(Surface);
            vkb::destroy_debug_utils_messenger(Instance, DebugMessenger);
            Instance.destroy();
        }

        void VkRendererState::Init(Window* window)
        {
            MANGO_PROFILE_SCOPE()

            vkb::InstanceBuilder builder;
            auto instanceRes =
                    builder.set_app_name("Mango")
                            .require_api_version(1, 4, 0)
#ifdef MANGO_DEBUG
                            .request_validation_layers()
#endif
                            .set_debug_callback([](VkDebugUtilsMessageSeverityFlagBitsEXT severity, VkDebugUtilsMessageTypeFlagsEXT,
                                                   const VkDebugUtilsMessengerCallbackDataEXT* data, void*) -> VkBool32 {
                                // Filter out unwanted messages

                                if (strcmp(data->pMessage,
                                           "Removing layer VK_LAYER_EOS_Overlay (C:\\Program Files (x86)\\Epic "
                                           "Games\\Launcher\\Portal\\Extras\\Overlay\\EOSOverlayVkLayer-Win64.json) because "
                                           "it is a duplicate of "
                                           "VK_LAYER_EOS_Overlay (C:\\Program Files (x86)\\Epic "
                                           "Games\\Launcher\\Portal\\Extras\\Overlay\\EOSOverlayVkLayer-Win32.json)") == 0)
                                {
                                    return vk::False;
                                }

                                if (strcmp(data->pMessage, "Layer VK_LAYER_OBS_HOOK uses API version 1.3 which is older than the "
                                                           "application specified API version of 1.4. May cause issues.") == 0)
                                {
                                    return vk::False;
                                }

                                if (strcmp(data->pMessage,
                                           "Layer VK_LAYER_RTSS uses API version 1.3 which is older than the application "
                                           "specified API version of 1.4. May cause issues.") == 0)
                                {
                                    return vk::False;
                                }

                                switch (severity)
                                {
                                    case VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT:
                                        break;
                                    case VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT:
                                        Logger::Info("{}", data->pMessage);
                                        break;
                                    case VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT:
                                        Logger::Warn("{}", data->pMessage);
                                        break;
                                    case VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT:
                                        Logger::Error("{}", data->pMessage);
                                        break;
                                    case VK_DEBUG_UTILS_MESSAGE_SEVERITY_FLAG_BITS_MAX_ENUM_EXT:
                                        Logger::Error("{}", data->pMessage);
                                        MANGO_EXIT_PROGRAM();
                                }

                                return VK_FALSE;
                            })
                            .build();

            ASSERT(instanceRes, "Failed to create instance");

            vkb::Instance vkbInstance = instanceRes.value();
            Instance = vkbInstance.instance;
            DebugMessenger = vkbInstance.debug_messenger;

            VkSurfaceKHR rawSurface = nullptr;

            if (VkResult _ = glfwCreateWindowSurface(Instance, window->GetNativeWindow(), nullptr, &rawSurface))
            {
                const char* msg;
                if (int res = glfwGetError(&msg); res != 0)
                {
                    if (msg != nullptr)
                        Logger::Error("{}", msg);
                }

                MANGO_EXIT_PROGRAM();
            }

            Surface = rawSurface;

            vkb::PhysicalDeviceSelector selector{vkbInstance};
            vk::PhysicalDeviceFeatures requiredFeatures10;
            requiredFeatures10.fillModeNonSolid = vk::True;
            vk::PhysicalDeviceVulkan13Features requiredFeatures13;
            requiredFeatures13.dynamicRendering = vk::True;
            requiredFeatures13.synchronization2 = vk::True;
            requiredFeatures13.shaderDemoteToHelperInvocation = vk::True;
            auto physRes = selector.set_surface(rawSurface)
                                   .set_minimum_version(1, 4)
                                   .set_required_features(requiredFeatures10)
                                   .set_required_features_13(requiredFeatures13)
                                   .require_dedicated_transfer_queue()
                                   .select();
            ASSERT(physRes, "{}", physRes.error().message());

            const vkb::PhysicalDevice& vkbPd = physRes.value();
            PhysicalDevice = vkbPd.physical_device;

            vkb::DeviceBuilder deviceBuilder{vkbPd};
            auto devRes = deviceBuilder.build();
            ASSERT(devRes, "Failed to build device");

            VkbDevice = devRes.value();
            Device = VkbDevice.device;

            {
                auto graphicsQueueRes = VkbDevice.get_queue_and_index(vkb::QueueType::graphics);
                ASSERT(graphicsQueueRes, "Failed to get graphics queue");
                GraphicsQueue = graphicsQueueRes.value().first;
                GraphicsQueueFamilyIdx = graphicsQueueRes.value().second;
            }

            {
                auto presentQueueRes = VkbDevice.get_queue_and_index(vkb::QueueType::present);
                ASSERT(presentQueueRes, "Failed to get graphics queue");
                PresentQueue = presentQueueRes.value().first;
                PresentQueueFamilyIdx = presentQueueRes.value().second;
            }

            {
                auto transferQueueRes = VkbDevice.get_queue_and_index(vkb::QueueType::transfer);
                ASSERT(transferQueueRes, "Failed to get graphics queue");
                TransferQueue = transferQueueRes.value().first;
                TransferQueueFamilyIdx = transferQueueRes.value().second;
            }

            vk::CommandPoolCreateInfo commandPoolInfo;
            commandPoolInfo.flags = vk::CommandPoolCreateFlagBits::eResetCommandBuffer;
            commandPoolInfo.queueFamilyIndex = GraphicsQueueFamilyIdx;
            [[maybe_unused]] vk::Result cmdPoolRes = Device.createCommandPool(&commandPoolInfo, nullptr, &GraphicsCommandPool);
            ASSERT(cmdPoolRes == vk::Result::eSuccess, "Failed to create command pool");

            GraphicsCommandBuffer = VkCommandBuffer{Device, GraphicsCommandPool};

            commandPoolInfo.queueFamilyIndex = TransferQueueFamilyIdx;
            cmdPoolRes = Device.createCommandPool(&commandPoolInfo, nullptr, &TransferCommandPool);
            ASSERT(cmdPoolRes == vk::Result::eSuccess, "Failed to create command pool");
            TransferCommandBuffer = VkCommandBuffer{Device, TransferCommandPool};

            vk::FenceCreateInfo fenceInfo;
            fenceInfo.flags = vk::FenceCreateFlagBits::eSignaled;
            vk::ResultValue<vk::Fence> fence = Device.createFence(fenceInfo);
            ASSERT(fence.result == vk::Result::eSuccess, "Failed to create fence");
            TransferFence = fence.value;

            fence = Device.createFence(fenceInfo);
            ASSERT(fence.result == vk::Result::eSuccess, "Failed to create fence");
            RenderFence = fence.value;

            std::array<vk::DescriptorPoolSize, 2> poolSizes;

            poolSizes[0].descriptorCount = 1000;
            poolSizes[0].type = vk::DescriptorType::eUniformBuffer;
            poolSizes[1].descriptorCount = 1000;
            poolSizes[1].type = vk::DescriptorType::eCombinedImageSampler;

            vk::DescriptorPoolCreateInfo poolInfo;
            poolInfo.maxSets = 500;
            poolInfo.poolSizeCount = poolSizes.size();
            poolInfo.pPoolSizes = poolSizes.data();

            vk::ResultValue<vk::DescriptorPool> poolRes = Device.createDescriptorPool(poolInfo);
            ASSERT(poolRes.result == vk::Result::eSuccess, "Failed to create descriptor pool");
            DescriptorPool = poolRes.value;

            int width, height;
            glfwGetWindowSize(window->GetNativeWindow(), &width, &height);

            auto available = PhysicalDevice.getSurfaceFormatsKHR(Surface).value;
            vk::SurfaceFormatKHR surfaceFormat = VkUtils::PickSurfaceFormat(available);
            Swapchain = Unique<VkSwapchain>::Create(VkbDevice, window->GetWidth(), window->GetHeight(), surfaceFormat);

            DepthImage = Image::Create(width, height, ImageFormat::Depth32, ImageType::Depth, ImageUsage::DepthAttachment, nullptr);

            TargetImage = Image::Create(window->GetWidth(), window->GetHeight(), VkUtils::VkFormatToImageFormat(surfaceFormat.format),
                                        ImageType::Color, ImageUsage::RenderTarget, nullptr);
        }

        bool VkRendererState::BeginFrame()
        {
            MANGO_PROFILE_SCOPE()

            [[maybe_unused]] vk::Result fenceRes = Device.waitForFences(RenderFence, vk::True, std::numeric_limits<U64>::max());
            ASSERT(fenceRes == vk::Result::eSuccess, "Failed to wait for fence");

            bool validSwapchain = false;
            std::tie(validSwapchain, CurrentSwapchainImage, CurrentSwapchainImageIdx) = Swapchain->NextImage();

            if (!validSwapchain)
            {
                return false;
            }

            GraphicsCommandBuffer.Begin();

            vk::CommandBuffer cmd = GraphicsCommandBuffer.Raw();

            auto* vkTargetImage = reinterpret_cast<VkImage*>(TargetImage.Raw());
            auto* vkDepthImage = reinterpret_cast<VkImage*>(DepthImage.Raw());

            vkTargetImage->TransitionLayout(cmd, vk::ImageLayout::eUndefined, vk::ImageLayout::eColorAttachmentOptimal,
                                            vk::PipelineStageFlagBits2::eNone, vk::PipelineStageFlagBits2::eColorAttachmentOutput,
                                            vk::AccessFlagBits2::eNone,
                                            vk::AccessFlagBits2::eColorAttachmentRead | vk::AccessFlagBits2::eColorAttachmentWrite);

            vkDepthImage->TransitionLayout(
                    cmd, vk::ImageLayout::eUndefined, vk::ImageLayout::eDepthAttachmentOptimal, vk::PipelineStageFlagBits2::eNone,
                    vk::PipelineStageFlagBits2::eEarlyFragmentTests | vk::PipelineStageFlagBits2::eLateFragmentTests,
                    vk::AccessFlagBits2::eNone,
                    vk::AccessFlagBits2::eDepthStencilAttachmentRead | vk::AccessFlagBits2::eDepthStencilAttachmentWrite);

            vk::Extent2D extent{TargetImage->GetWidth(), TargetImage->GetHeight()};

            GraphicsCommandBuffer.BeginRendering(vkTargetImage->GetView(), vkDepthImage->GetView(), extent);

            vk::Viewport viewport;
            viewport.x = 0.0f;
            viewport.y = 0.0f;
            viewport.width = static_cast<F32>(extent.width);
            viewport.height = static_cast<F32>(extent.height);
            viewport.minDepth = 0.0f;
            viewport.maxDepth = 1.0f;

            cmd.setViewport(0, viewport);

            vk::Rect2D scissor;
            scissor.offset = vk::Offset2D{0, 0};
            scissor.extent = extent;

            cmd.setScissor(0, scissor);

            return true;
        }

        void VkRendererState::EndFrame() const
        {
            MANGO_PROFILE_SCOPE()

            GraphicsCommandBuffer.EndRendering();

            vk::CommandBuffer cmd = GraphicsCommandBuffer.Raw();

            VkUtils::TransitionImageLayout(cmd, vk::ImageLayout::eColorAttachmentOptimal, vk::ImageLayout::ePresentSrcKHR,
                                           vk::PipelineStageFlagBits2::eColorAttachmentOutput, vk::PipelineStageFlagBits2::eNone,
                                           vk::AccessFlagBits2::eColorAttachmentWrite, vk::AccessFlagBits2::eNone,
                                           vk::ImageAspectFlagBits::eColor, CurrentSwapchainImage);

            GraphicsCommandBuffer.End();

            vk::Semaphore imageAvailable = Swapchain->IsImageAvailable();
            vk::Semaphore renderFinished = Swapchain->IsRenderFinished(CurrentSwapchainImageIdx);

            vk::PipelineStageFlags waitStage = vk::PipelineStageFlagBits::eAllCommands;

            vk::SubmitInfo submission;
            submission.waitSemaphoreCount = 1;
            submission.pWaitSemaphores = &imageAvailable;
            submission.pWaitDstStageMask = &waitStage;

            submission.commandBufferCount = 1;
            submission.pCommandBuffers = &cmd;

            submission.signalSemaphoreCount = 1;
            submission.pSignalSemaphores = &renderFinished;

            [[maybe_unused]] vk::Result fenceRes = Device.resetFences(RenderFence);
            ASSERT(fenceRes == vk::Result::eSuccess, "Failed to reset fence");

            [[maybe_unused]] vk::Result res = GraphicsQueue.submit(submission, RenderFence);
            ASSERT(res == vk::Result::eSuccess, "Failed to submit graphics queue");

            vk::SwapchainKHR swapchain = Swapchain->Raw();

            vk::PresentInfoKHR presentInfo;
            presentInfo.waitSemaphoreCount = 1;
            presentInfo.pWaitSemaphores = &renderFinished;

            presentInfo.swapchainCount = 1;
            presentInfo.pSwapchains = &swapchain;
            presentInfo.pImageIndices = &CurrentSwapchainImageIdx;

            [[maybe_unused]] vk::Result presentResult = PresentQueue.presentKHR(presentInfo);
            ASSERT(presentResult == vk::Result::eSuccess || presentResult == vk::Result::eSuboptimalKHR,
                   "Failed to present swapchain image");
        }

        void VkRendererState::BeginImGuiRendering() const
        {
            MANGO_PROFILE_SCOPE()

            GraphicsCommandBuffer.EndRendering();

            if (AutoPresent)
            {
                CopyTargetToSwapchain();
            } else
            {
                PrepareTargetForSampling();
                PrepareSwapchainForRendering();
            }

            vk::Extent2D extent{TargetImage->GetWidth(), TargetImage->GetHeight()};

            GraphicsCommandBuffer.BeginRendering(Swapchain->GetImageView(CurrentSwapchainImageIdx), vk::ImageView{}, extent,
                                                 AutoPresent ? vk::AttachmentLoadOp::eLoad : vk::AttachmentLoadOp::eClear);
        }

        void VkRendererState::DrawIndexed(U32 indexCount) const { GraphicsCommandBuffer.Raw().drawIndexed(indexCount, 1, 0, 0, 0); }

        void VkRendererState::SetVertexBuffer(const Shared<VertexBuffer>& vertexBuffer, U32 binding) const
        {
            vk::Buffer buffer = reinterpret_cast<VkVertexBuffer*>(vertexBuffer.Raw())->GetBuffer();
            GraphicsCommandBuffer.Raw().bindVertexBuffers(binding, buffer, {0u});
        }

        void VkRendererState::SetIndexBuffer(const Shared<IndexBuffer>& indexBuffer) const
        {
            vk::Buffer buffer = reinterpret_cast<VkIndexBuffer*>(indexBuffer.Raw())->GetBuffer();
            GraphicsCommandBuffer.Raw().bindIndexBuffer(buffer, 0, vk::IndexType::eUint32);
        }

        void VkRendererState::SetPipeline(PipelineHandle pipeline) const
        {
            vk::Pipeline raw = reinterpret_cast<VkPipeline*>(PipelineManager::ToRaw(pipeline))->GetPipeline();
            GraphicsCommandBuffer.Raw().bindPipeline(vk::PipelineBindPoint::eGraphics, raw);
        }

        void VkRendererState::SubmitTransfer() const
        {
            MANGO_PROFILE_SCOPE()

            vk::CommandBuffer transferCommandBuffer = TransferCommandBuffer.Raw();

            vk::SubmitInfo submission;
            submission.commandBufferCount = 1;
            submission.pCommandBuffers = &transferCommandBuffer;

            [[maybe_unused]] vk::Result waitRes = Device.waitForFences(TransferFence, vk::True, std::numeric_limits<U64>::max());

            ASSERT(waitRes == vk::Result::eSuccess, "Failed to wait for transfer fence");

            [[maybe_unused]] vk::Result resetRes = Device.resetFences(TransferFence);
            ASSERT(resetRes == vk::Result::eSuccess, "Failed to reset transfer fence");

            [[maybe_unused]] vk::Result res = TransferQueue.submit(submission, TransferFence);

            ASSERT(res == vk::Result::eSuccess, "Failed to submit transfer command buffer");
        }

        void VkRendererState::WaitForTransfer() const
        {
            [[maybe_unused]] vk::Result waitRes = Device.waitForFences(TransferFence, vk::True, std::numeric_limits<U64>::max());
            ASSERT(waitRes == vk::Result::eSuccess, "Failed to wait for transfer operation complete");
        }

        void VkRendererState::ResizeTarget(U32 width, U32 height) const
        {
            Swapchain->Recreate(VkbDevice, width, height);
            DepthImage->Resize(width, height);
            TargetImage->Resize(width, height);
        }

        void VkRendererState::CopyTargetToSwapchain() const
        {
            auto* vkTargetImage = reinterpret_cast<VkImage*>(TargetImage.Raw());

            vk::CommandBuffer cmd = GraphicsCommandBuffer.Raw();

            vkTargetImage->TransitionLayout(cmd, vk::ImageLayout::eColorAttachmentOptimal, vk::ImageLayout::eTransferSrcOptimal,
                                            vk::PipelineStageFlagBits2::eColorAttachmentOutput, vk::PipelineStageFlagBits2::eTransfer,
                                            vk::AccessFlagBits2::eColorAttachmentWrite, vk::AccessFlagBits2::eTransferRead);

            VkUtils::TransitionImageLayout(cmd, vk::ImageLayout::eUndefined, vk::ImageLayout::eTransferDstOptimal,
                                           vk::PipelineStageFlagBits2::eTransfer, vk::PipelineStageFlagBits2::eTransfer,
                                           vk::AccessFlagBits2::eNone, vk::AccessFlagBits2::eTransferWrite,
                                           vk::ImageAspectFlagBits::eColor, CurrentSwapchainImage);

            vk::ImageCopy region;
            region.srcSubresource.layerCount = 1;
            region.srcSubresource.aspectMask = vk::ImageAspectFlagBits::eColor;

            region.dstSubresource.layerCount = 1;
            region.dstSubresource.aspectMask = vk::ImageAspectFlagBits::eColor;

            region.extent = vk::Extent3D{TargetImage->GetWidth(), TargetImage->GetHeight(), 1};

            cmd.copyImage(vkTargetImage->GetImage(), vk::ImageLayout::eTransferSrcOptimal, CurrentSwapchainImage,
                          vk::ImageLayout::eTransferDstOptimal, region);

            VkUtils::TransitionImageLayout(cmd, vk::ImageLayout::eTransferDstOptimal, vk::ImageLayout::eColorAttachmentOptimal,
                                           vk::PipelineStageFlagBits2::eTransfer, vk::PipelineStageFlagBits2::eColorAttachmentOutput,
                                           vk::AccessFlagBits2::eTransferWrite,
                                           vk::AccessFlagBits2::eColorAttachmentRead | vk::AccessFlagBits2::eColorAttachmentWrite,
                                           vk::ImageAspectFlagBits::eColor, CurrentSwapchainImage);
        }

        void VkRendererState::PrepareTargetForSampling() const
        {
            auto* vkTargetImage = reinterpret_cast<VkImage*>(TargetImage.Raw());

            vkTargetImage->TransitionLayout(
                    GraphicsCommandBuffer.Raw(), vk::ImageLayout::eColorAttachmentOptimal, vk::ImageLayout::eShaderReadOnlyOptimal,
                    vk::PipelineStageFlagBits2::eColorAttachmentOutput, vk::PipelineStageFlagBits2::eFragmentShader,
                    vk::AccessFlagBits2::eColorAttachmentWrite, vk::AccessFlagBits2::eShaderSampledRead);
        }

        void VkRendererState::PrepareSwapchainForRendering() const
        {
            VkUtils::TransitionImageLayout(
                    GraphicsCommandBuffer.Raw(), vk::ImageLayout::eUndefined, vk::ImageLayout::eColorAttachmentOptimal,
                    vk::PipelineStageFlagBits2::eColorAttachmentOutput, vk::PipelineStageFlagBits2::eColorAttachmentOutput,
                    vk::AccessFlagBits2::eNone, vk::AccessFlagBits2::eColorAttachmentWrite, vk::ImageAspectFlagBits::eColor,
                    CurrentSwapchainImage);
        }

        VkRendererState* s_VkState = nullptr;
        bool s_Rendering = false;
    } // namespace

    void VkRendererAPI::Init(Window* window)
    {
        s_VkState = Engine::GetArena().Create<VkRendererState>();
        s_VkState->Init(window);
    }

    void VkRendererAPI::Shutdown() { Engine::GetArena().Destroy<VkRendererState>(s_VkState); }

    bool VkRendererAPI::BeginFrame()
    {
        s_Rendering = s_VkState->BeginFrame();
        return s_Rendering;
    }

    void VkRendererAPI::EndFrame()
    {
        s_VkState->EndFrame();
        s_Rendering = false;
    }

    void VkRendererAPI::BeginImGuiRendering() { s_VkState->BeginImGuiRendering(); }

    void VkRendererAPI::DrawIndexed(U32 indexCount)
    {
        ASSERT(s_Rendering, "To draw, the renderer must be rendering");
        s_VkState->DrawIndexed(indexCount);
    }

    void VkRendererAPI::SetVertexBuffer(const Shared<VertexBuffer>& vertexBuffer, U32 binding)
    {
        ASSERT(s_Rendering, "To set a vertex buffer, the renderer must be rendering");
        s_VkState->SetVertexBuffer(vertexBuffer, binding);
    }

    void VkRendererAPI::SetIndexBuffer(const Shared<IndexBuffer>& indexBuffer)
    {
        ASSERT(s_Rendering, "To set a index buffer, the renderer must be rendering");
        s_VkState->SetIndexBuffer(indexBuffer);
    }

    void VkRendererAPI::SetPipeline(PipelineHandle pipeline)
    {
        ASSERT(s_Rendering, "To set the pipeline, the renderer must be rendering");
        s_VkState->SetPipeline(pipeline);
    }

    void VkRendererAPI::WaitIdle()
    {
        [[maybe_unused]] vk::Result waitRes = s_VkState->Device.waitIdle();
        ASSERT(waitRes == vk::Result::eSuccess, "Failed to wait for device idle");
    }

    void VkRendererAPI::SetAutoPresent(bool present) { s_VkState->AutoPresent = present; }

    std::vector<vk::DescriptorSet> VkRendererAPI::AllocateDescriptorSet(const std::vector<vk::DescriptorSetLayout>& layouts)
    {
        MANGO_PROFILE_SCOPE()

        vk::DescriptorSetAllocateInfo info;
        info.descriptorPool = s_VkState->DescriptorPool;
        info.descriptorSetCount = static_cast<U32>(layouts.size());
        info.pSetLayouts = layouts.data();

        vk::ResultValue<std::vector<vk::DescriptorSet>> res = s_VkState->Device.allocateDescriptorSets(info);
        ASSERT(res.result == vk::Result::eSuccess, "Failed to allocate descriptor sets");
        return res.value;
    }

    void VkRendererAPI::SubmitTransfer() { s_VkState->SubmitTransfer(); }

    void VkRendererAPI::WaitForTransfer() { s_VkState->WaitForTransfer(); }

    void VkRendererAPI::ResizeTarget(U32 width, U32 height)
    {
        MANGO_PROFILE_SCOPE()

        if (width == 0 || height == 0)
            return;

        WaitIdle();

        s_VkState->ResizeTarget(width, height);
    }

    vk::Instance VkRendererAPI::GetInstance() { return s_VkState->Instance; }

    vk::PhysicalDevice VkRendererAPI::GetPhysicalDevice() { return s_VkState->PhysicalDevice; }

    vk::Device VkRendererAPI::GetDevice() { return s_VkState->Device; }

    VkSwapchain* VkRendererAPI::GetSwapchain() { return s_VkState->Swapchain.Raw(); }

    U32 VkRendererAPI::GetGraphicsQueueFamilyIdx() { return s_VkState->GraphicsQueueFamilyIdx; }

    vk::Queue VkRendererAPI::GetGraphicsQueue() { return s_VkState->GraphicsQueue; }

    vk::CommandBuffer VkRendererAPI::GetGraphicsCommandBufferRaw() { return s_VkState->GraphicsCommandBuffer.Raw(); }

    U32 VkRendererAPI::GetTransferQueueFamilyIdx() { return s_VkState->TransferQueueFamilyIdx; }

    vk::Queue VkRendererAPI::GetTransferQueue() { return s_VkState->TransferQueue; }

    vk::CommandBuffer VkRendererAPI::GetTransferCommandBufferRaw() { return s_VkState->TransferCommandBuffer.Raw(); }

    vk::SurfaceFormatKHR VkRendererAPI::GetSurfaceFormat() { return s_VkState->Swapchain->GetFormat(); }

    vk::Format VkRendererAPI::GetDepthFormat() { return reinterpret_cast<VkImage*>(s_VkState->DepthImage.Raw())->GetVkFormat(); }

    Shared<Image>& VkRendererAPI::GetTargetImage() { return s_VkState->TargetImage; }
} // namespace Mango::Driver::Vulkan
