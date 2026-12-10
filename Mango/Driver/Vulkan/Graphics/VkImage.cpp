module;
#include "Mango/Core/Debug/Profile.hpp"
#include "Mango/Core/Macro/Macro.hpp"
#include <cassert>
#include <imgui_impl_vulkan.h>
#include <vulkan/vulkan.hpp>

module Mango.Driver.Vulkan;
import Mango.Core;
import std;

namespace Mango::Driver::Vulkan {
    namespace {
        namespace Utils {
            vk::ImageAspectFlags MangoImageTypeToVulkanImageAspect(ImageType type)
            {
                switch (type)
                {
                    case ImageType::Color:
                        return vk::ImageAspectFlagBits::eColor;
                    case ImageType::Depth:
                        return vk::ImageAspectFlagBits::eDepth;
                }

                Logger::Error("Invalid image type");
                MANGO_EXIT_PROGRAM();
            }

            vk::ImageUsageFlags MangoImageUsageToVulkanImageUsage(ImageUsage usage)
            {
                switch (usage)
                {
                    case ImageUsage::ColorAttachment:
                        return vk::ImageUsageFlagBits::eTransferSrc | vk::ImageUsageFlagBits::eColorAttachment;
                    case ImageUsage::DepthAttachment:
                        return vk::ImageUsageFlagBits::eDepthStencilAttachment;
                    case ImageUsage::Texture:
                        return vk::ImageUsageFlagBits::eTransferDst | vk::ImageUsageFlagBits::eSampled;
                    case ImageUsage::RenderTarget:
                        return vk::ImageUsageFlagBits::eColorAttachment | vk::ImageUsageFlagBits::eSampled |
                               vk::ImageUsageFlagBits::eTransferSrc;
                }

                Logger::Error("Invalid image usage");
                MANGO_EXIT_PROGRAM();
            }
        } // namespace Utils
    } // namespace

    VkImage::VkImage(U32 width, U32 height, ImageFormat format, ImageType type, ImageUsage usage, const void* data) :
        Image(width, height, format), m_Usage(usage), m_VkUsage(Utils::MangoImageUsageToVulkanImageUsage(usage)),
        m_VkFormat(VkUtils::ImageFormatToVk(format)), m_Aspect(Utils::MangoImageTypeToVulkanImageAspect(type))
    {
        MANGO_PROFILE_SCOPE()

        ASSERT(IsFormatSupported(), "Image format {} is not supported for this usage on this device", vk::to_string(m_VkFormat));

        CreateSampler();

        if (width == 0 || height == 0)
            return;

        Allocate();

        if (data)
            VkImage::SetData(data);
    }

    VkImage::~VkImage()
    {
        MANGO_PROFILE_SCOPE()

        if (m_RegisteredToImGui)
            VkImage::UnRegisterFromImGui();

        Free();
        VkRendererAPI::GetDevice().destroySampler(m_Sampler);
    }

    void VkImage::Resize(U32 width, U32 height)
    {
        MANGO_PROFILE_SCOPE()

        if (width == 0 || height == 0)
            return;

        if (m_Width == width && m_Height == height)
            return;

        m_Width = width;
        m_Height = height;

        bool wasRegisteredToImGui = m_RegisteredToImGui;

        if (wasRegisteredToImGui)
            UnRegisterFromImGui();

        Free();
        Allocate();

        if (wasRegisteredToImGui)
            RegisterToImGui();
    }

    void VkImage::TransitionLayout(vk::CommandBuffer commandBuffer, vk::ImageLayout from, vk::ImageLayout to,
                                   vk::PipelineStageFlags2 srcStage, vk::PipelineStageFlags2 dstStage, vk::AccessFlags2 srcAccess,
                                   vk::AccessFlags2 dstAccess) const
    {
        VkUtils::TransitionImageLayout(commandBuffer, from, to, srcStage, dstStage, srcAccess, dstAccess, m_Aspect, m_Image);
    }

    void VkImage::SetData(const void* data)
    {
        MANGO_PROFILE_SCOPE()

        ASSERT(m_VkUsage & vk::ImageUsageFlagBits::eTransferDst, "Image was not created with an usage that allows uploading data");

        vk::PhysicalDevice pd = VkRendererAPI::GetPhysicalDevice();
        vk::Device d = VkRendererAPI::GetDevice();

        const USize size = GetDataSize();

        vk::BufferCreateInfo stagingBufferInfo;
        stagingBufferInfo.size = size;
        stagingBufferInfo.usage = vk::BufferUsageFlagBits::eTransferSrc;
        stagingBufferInfo.sharingMode = vk::SharingMode::eExclusive;

        vk::ResultValue<vk::Buffer> stagingBufferRes = d.createBuffer(stagingBufferInfo);
        ASSERT(stagingBufferRes.result == vk::Result::eSuccess, "Failed to create staging buffer");
        vk::Buffer stagingBuffer = stagingBufferRes.value;

        vk::MemoryRequirements memoryRequirements = d.getBufferMemoryRequirements(stagingBuffer);

        vk::MemoryAllocateInfo allocInfo;
        allocInfo.allocationSize = memoryRequirements.size;
        allocInfo.memoryTypeIndex =
                VkUtils::FindMemoryTypeIdx(memoryRequirements.memoryTypeBits,
                                           vk::MemoryPropertyFlagBits::eHostVisible | vk::MemoryPropertyFlagBits::eHostCoherent, pd);

        vk::ResultValue<vk::DeviceMemory> stagingMemoryRes = d.allocateMemory(allocInfo);
        ASSERT(stagingMemoryRes.result == vk::Result::eSuccess, "Failed to allocate memory for staging buffer");
        vk::DeviceMemory stagingMemory = stagingMemoryRes.value;

        vk::Result memoryBindRes = d.bindBufferMemory(stagingBuffer, stagingMemory, 0);
        ASSERT(memoryBindRes == vk::Result::eSuccess, "Failed to bind staging buffer memory to buffer");

        vk::ResultValue<void*> mapRes = d.mapMemory(stagingMemory, 0, size);
        ASSERT(mapRes.result == vk::Result::eSuccess, "Failed to map memory of staging buffer");
        memcpy(mapRes.value, data, size);
        d.unmapMemory(stagingMemory);

        vk::CommandBuffer transferCommandBuffer = VkRendererAPI::GetTransferCommandBufferRaw();

        vk::CommandBufferBeginInfo beginInfo;
        beginInfo.flags = vk::CommandBufferUsageFlagBits::eOneTimeSubmit;
        vk::Result beginRes = transferCommandBuffer.begin(beginInfo);
        ASSERT(beginRes == vk::Result::eSuccess, "Failed to begin transfer command buffer recording");

        TransitionLayout(transferCommandBuffer, vk::ImageLayout::eUndefined, vk::ImageLayout::eTransferDstOptimal,
                         vk::PipelineStageFlagBits2::eNone, vk::PipelineStageFlagBits2::eCopy, vk::AccessFlagBits2::eNone,
                         vk::AccessFlagBits2::eTransferWrite);

        vk::BufferImageCopy region;
        region.imageSubresource.aspectMask = m_Aspect;
        region.imageSubresource.mipLevel = 0;
        region.imageSubresource.baseArrayLayer = 0;
        region.imageSubresource.layerCount = 1;
        region.imageExtent = vk::Extent3D{m_Width, m_Height, 1};
        transferCommandBuffer.copyBufferToImage(stagingBuffer, m_Image, vk::ImageLayout::eTransferDstOptimal, region);

        TransitionLayout(transferCommandBuffer, vk::ImageLayout::eTransferDstOptimal, vk::ImageLayout::eShaderReadOnlyOptimal,
                         vk::PipelineStageFlagBits2::eCopy, vk::PipelineStageFlagBits2::eNone, vk::AccessFlagBits2::eTransferWrite,
                         vk::AccessFlagBits2::eNone);

        vk::Result endRes = transferCommandBuffer.end();
        ASSERT(endRes == vk::Result::eSuccess, "Failed to end transfer command buffer recording");

        VkRendererAPI::SubmitTransfer();
        VkRendererAPI::WaitForTransfer();

        d.destroyBuffer(stagingBuffer);
        d.free(stagingMemory);
    }

    void VkImage::Allocate()
    {
        MANGO_PROFILE_SCOPE()

        vk::PhysicalDevice pd = VkRendererAPI::GetPhysicalDevice();
        vk::Device d = VkRendererAPI::GetDevice();

        vk::ImageCreateInfo imageInfo;
        imageInfo.imageType = vk::ImageType::e2D;
        imageInfo.format = m_VkFormat;
        imageInfo.extent = vk::Extent3D{m_Width, m_Height, 1};
        imageInfo.mipLevels = 1;
        imageInfo.arrayLayers = 1;
        imageInfo.samples = vk::SampleCountFlagBits::e1;
        imageInfo.tiling = vk::ImageTiling::eOptimal;
        imageInfo.usage = m_VkUsage;
        imageInfo.initialLayout = vk::ImageLayout::eUndefined;

        std::array queueFamilies = {VkRendererAPI::GetGraphicsQueueFamilyIdx(), VkRendererAPI::GetTransferQueueFamilyIdx()};
        if (m_Usage == ImageUsage::Texture && queueFamilies[0] != queueFamilies[1])
        {
            imageInfo.sharingMode = vk::SharingMode::eConcurrent;
            imageInfo.queueFamilyIndexCount = static_cast<U32>(queueFamilies.size());
            imageInfo.pQueueFamilyIndices = queueFamilies.data();
        } else
        {
            imageInfo.sharingMode = vk::SharingMode::eExclusive;
        }

        vk::ResultValue<vk::Image> imageRes = d.createImage(imageInfo);
        ASSERT(imageRes.result == vk::Result::eSuccess, "Failed to create vulkan image");
        m_Image = imageRes.value;

        vk::MemoryRequirements memoryRequirements = d.getImageMemoryRequirements(m_Image);
        vk::MemoryAllocateInfo allocInfo;
        allocInfo.allocationSize = memoryRequirements.size;
        allocInfo.memoryTypeIndex =
                VkUtils::FindMemoryTypeIdx(memoryRequirements.memoryTypeBits, vk::MemoryPropertyFlagBits::eDeviceLocal, pd);
        vk::ResultValue<vk::DeviceMemory> memory = d.allocateMemory(allocInfo);
        ASSERT(memory.result == vk::Result::eSuccess, "Failed to allocate memory for image");
        m_Memory = memory.value;

        vk::Result memoryBindRes = d.bindImageMemory(m_Image, m_Memory, 0);
        ASSERT(memoryBindRes == vk::Result::eSuccess, "Failed to bind image memory");

        vk::ImageViewCreateInfo viewInfo;
        viewInfo.image = m_Image;
        viewInfo.viewType = vk::ImageViewType::e2D;
        viewInfo.format = m_VkFormat;
        viewInfo.subresourceRange.aspectMask = m_Aspect;
        viewInfo.subresourceRange.layerCount = 1;
        viewInfo.subresourceRange.baseArrayLayer = 0;
        viewInfo.subresourceRange.levelCount = 1;
        viewInfo.subresourceRange.baseMipLevel = 0;

        vk::ResultValue<vk::ImageView> view = d.createImageView(viewInfo);
        ASSERT(view.result == vk::Result::eSuccess, "Failed to create image view");
        m_View = view.value;
    }

    void VkImage::Free()
    {
        vk::Device d = VkRendererAPI::GetDevice();

        d.destroyImageView(m_View);
        d.destroyImage(m_Image);
        d.free(m_Memory);

        m_View = nullptr;
        m_Image = nullptr;
        m_Memory = nullptr;
    }

    void VkImage::CreateSampler()
    {
        MANGO_PROFILE_SCOPE()

        // TODO: Params
        vk::SamplerCreateInfo samplerInfo;
        samplerInfo.magFilter = vk::Filter::eLinear;
        samplerInfo.minFilter = vk::Filter::eLinear;
        samplerInfo.mipmapMode = vk::SamplerMipmapMode::eLinear;
        samplerInfo.addressModeU = vk::SamplerAddressMode::eRepeat;
        samplerInfo.addressModeV = vk::SamplerAddressMode::eRepeat;
        samplerInfo.addressModeW = vk::SamplerAddressMode::eRepeat;
        samplerInfo.minLod = 0.0f;
        samplerInfo.maxLod = vk::LodClampNone;
        samplerInfo.anisotropyEnable = vk::False;
        samplerInfo.maxAnisotropy = 1.0f;

        vk::ResultValue<vk::Sampler> sampler = VkRendererAPI::GetDevice().createSampler(samplerInfo);
        ASSERT(sampler.result == vk::Result::eSuccess, "Failed to create sampler");
        m_Sampler = sampler.value;
    }

    USize VkImage::GetDataSize() const { return static_cast<USize>(m_Width) * m_Height * ImageFormatBytesPerPixel(m_Format); }

    bool VkImage::IsFormatSupported() const
    {
        vk::FormatProperties properties = VkRendererAPI::GetPhysicalDevice().getFormatProperties(m_VkFormat);
        vk::FormatFeatureFlags features = properties.optimalTilingFeatures;

        if (m_VkUsage & vk::ImageUsageFlagBits::eSampled && !(features & vk::FormatFeatureFlagBits::eSampledImage))
            return false;
        if (m_VkUsage & vk::ImageUsageFlagBits::eColorAttachment && !(features & vk::FormatFeatureFlagBits::eColorAttachment))
            return false;
        if (m_VkUsage & vk::ImageUsageFlagBits::eTransferDst && !(features & vk::FormatFeatureFlagBits::eTransferDst))
            return false;
        if (m_VkUsage & vk::ImageUsageFlagBits::eTransferSrc && !(features & vk::FormatFeatureFlagBits::eTransferSrc))
            return false;

        return true;
    }
} // namespace Mango::Driver::Vulkan
