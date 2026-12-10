#include "VkPipeline.hpp"

#include "Driver/Vulkan/Pipeline/VkShaderCompiler.hpp"
#include "Driver/Vulkan/Renderer/VkRendererAPI.hpp"
#include "Mango/Core/Core.hpp"
#include "Mango/Core/Filesystem.hpp"
#include "Mango/Debug/Profile.hpp"

namespace Mango::Driver::Vulkan {
    namespace {
        namespace Utils {
            vk::Format ShaderDataTypeToVkFormat(ShaderDataType type)
            {
                switch (type)
                {
                    case ShaderDataType::Float:
                        return vk::Format::eR32Sfloat;
                    case ShaderDataType::Float2:
                        return vk::Format::eR32G32Sfloat;
                    case ShaderDataType::Float3:
                        return vk::Format::eR32G32B32Sfloat;
                    case ShaderDataType::Float4:
                        return vk::Format::eR32G32B32A32Sfloat;
                }

                Logger::Error("Invalid shader data type");
                MANGO_EXIT_PROGRAM();
            }

            std::vector<vk::VertexInputAttributeDescription> VertexInputAttributeDesc(const std::vector<ShaderDataType>& elements,
                                                                                      U32 binding, U32 startLocation)
            {
                std::vector<vk::VertexInputAttributeDescription> result;
                U32 currentStride = 0;

                for (U32 i = 0; i < elements.size(); i++)
                {
                    vk::VertexInputAttributeDescription desc;

                    desc.format = ShaderDataTypeToVkFormat(elements[i]);
                    desc.binding = binding;
                    desc.location = startLocation + i;
                    desc.offset = currentStride;

                    currentStride += ShaderDataTypeSize(elements[i]);

                    result.emplace_back(desc);
                }

                return result;
            }

            vk::VertexInputBindingDescription VertexInputBindingDesc(const VertexBufferLayout& layout, U32 binding,
                                                                     vk::VertexInputRate inputRate)
            {
                vk::VertexInputBindingDescription desc;

                desc.binding = binding;
                desc.stride = static_cast<U32>(layout.Stride);
                desc.inputRate = inputRate;

                return desc;
            }

            vk::PrimitiveTopology PipelineInputTypeToTopology(PipelineInputType type)
            {
                switch (type)
                {
                    case PipelineInputType::TriangleList:
                        return vk::PrimitiveTopology::eTriangleList;
                    case PipelineInputType::TriangleStrip:
                        return vk::PrimitiveTopology::eTriangleStrip;
                    case PipelineInputType::Point:
                        return vk::PrimitiveTopology::ePointList;
                    case PipelineInputType::Line:
                        return vk::PrimitiveTopology::eLineList;
                }

                Logger::Error("Invalid pipeline input type");
                MANGO_EXIT_PROGRAM();
            }

            vk::PolygonMode PipelinePolygonModeToVk(PipelinePolygonMode mode)
            {
                switch (mode)
                {
                    case PipelinePolygonMode::Fill:
                        return vk::PolygonMode::eFill;
                    case PipelinePolygonMode::Line:
                        return vk::PolygonMode::eLine;
                    case PipelinePolygonMode::Point:
                        return vk::PolygonMode::ePoint;
                }

                Logger::Error("Invalid pipeline polygon mode");
                MANGO_EXIT_PROGRAM();
            }

            vk::CullModeFlags PipelineCullModeToVk(PipelineCullMode mode)
            {
                switch (mode)
                {
                    case PipelineCullMode::None:
                        return vk::CullModeFlagBits::eNone;
                    case PipelineCullMode::Back:
                        return vk::CullModeFlagBits::eBack;
                    case PipelineCullMode::Front:
                        return vk::CullModeFlagBits::eFront;
                }

                Logger::Error("Invalid pipeline cull mode");
                MANGO_EXIT_PROGRAM();
            }

            vk::FrontFace PipelineFaceToVk(PipelineFace face)
            {
                switch (face)
                {
                    case PipelineFace::CounterClockWise:
                        return vk::FrontFace::eCounterClockwise;
                    case PipelineFace::ClockWise:
                        return vk::FrontFace::eClockwise;
                }

                Logger::Error("Invalid pipeline face");
                MANGO_EXIT_PROGRAM();
            }

            vk::DescriptorType PipelineDescTypeToVk(PipelineDescriptorType type)
            {
                switch (type)
                {
                    case PipelineDescriptorType::UniformBuffer:
                        return vk::DescriptorType::eUniformBuffer;
                    case PipelineDescriptorType::Texture:
                        return vk::DescriptorType::eCombinedImageSampler;
                }

                Logger::Error("Invalid pipeline descriptor");
                MANGO_EXIT_PROGRAM();
            }

            vk::ShaderStageFlags PipelineStageToVk(PipelineStage stage)
            {
                switch (stage)
                {
                    case PipelineStage::None:
                        Logger::Error("Invalid pipeline stage");
                        MANGO_EXIT_PROGRAM();
                    case PipelineStage::Vertex:
                        return vk::ShaderStageFlagBits::eVertex;
                    case PipelineStage::Fragment:
                        return vk::ShaderStageFlagBits::eFragment;
                    case PipelineStage::All:
                        return vk::ShaderStageFlagBits::eVertex | vk::ShaderStageFlagBits::eFragment;
                }

                Logger::Error("Invalid pipeline stage");
                MANGO_EXIT_PROGRAM();
            }
        } // namespace Utils
    } // namespace

    VkPipeline::VkPipeline(const PipelineInfo& info, const File& vertShader, const File& fragShader)
    {
        MANGO_PROFILE_SCOPE()

        CreateDescriptorSets(info.PipelineLayout);
        CreatePipelineLayout();
        CreatePipeline(info, vertShader, fragShader);
    }

    VkPipeline::~VkPipeline()
    {
        MANGO_PROFILE_SCOPE()

        vk::Device d = VkRendererAPI::GetDevice();

        d.destroyPipeline(m_Pipeline);
        d.destroyPipelineLayout(m_Layout);

        for (auto layout : m_DescriptorSetLayouts)
            d.destroyDescriptorSetLayout(layout);
    }

    void VkPipeline::CreateDescriptorSets(const PipelineLayout& layout)
    {
        MANGO_PROFILE_SCOPE()

        vk::Device d = VkRendererAPI::GetDevice();

        U32 maxSet = 0;

        for (const auto& entry : layout.DescriptorSets)
            maxSet = std::max(maxSet, entry.Set);

        if (!layout.DescriptorSets.empty())
            m_DescriptorSetLayouts.resize(maxSet + 1);

        for (const auto& [descriptors, Set, stage] : layout.DescriptorSets)
        {
            std::vector<vk::DescriptorSetLayoutBinding> bindings;
            bindings.reserve(descriptors.size());

            for (auto descriptor : descriptors)
            {
                vk::DescriptorSetLayoutBinding binding;
                binding.binding = descriptor.Binding;
                binding.descriptorType = Utils::PipelineDescTypeToVk(descriptor.Type);
                binding.descriptorCount = 1;
                binding.stageFlags = Utils::PipelineStageToVk(stage);

                bindings.emplace_back(binding);
            }

            vk::DescriptorSetLayoutCreateInfo setInfo;
            setInfo.bindingCount = static_cast<U32>(bindings.size());
            setInfo.pBindings = bindings.data();

            vk::ResultValue<vk::DescriptorSetLayout> setRes = d.createDescriptorSetLayout(setInfo);
            ASSERT(setRes.result == vk::Result::eSuccess, "Failed to create descriptor set layout");

            m_DescriptorSetLayouts[Set] = setRes.value;
        }
    }

    void VkPipeline::CreatePipelineLayout()
    {
        MANGO_PROFILE_SCOPE()

        vk::Device d = VkRendererAPI::GetDevice();

        vk::PipelineLayoutCreateInfo pipelineLayoutInfo;
        pipelineLayoutInfo.setLayoutCount = static_cast<U32>(m_DescriptorSetLayouts.size());
        pipelineLayoutInfo.pSetLayouts = m_DescriptorSetLayouts.data();
        pipelineLayoutInfo.pushConstantRangeCount = 0;

        vk::ResultValue<vk::PipelineLayout> layoutRes = d.createPipelineLayout(pipelineLayoutInfo);
        ASSERT(layoutRes.result == vk::Result::eSuccess, "Failed to create pipeline layout");
        m_Layout = layoutRes.value;
    }

    void VkPipeline::CreatePipeline(const PipelineInfo& info, const File& vertShader, const File& fragShader)
    {
        MANGO_PROFILE_SCOPE()

        vk::SurfaceFormatKHR surfaceFormat = VkRendererAPI::GetSurfaceFormat();
        vk::Format depthFormat = VkRendererAPI::GetDepthFormat();

        vk::PipelineRenderingCreateInfo renderingInfo;
        renderingInfo.colorAttachmentCount = 1;
        renderingInfo.pColorAttachmentFormats = &surfaceFormat.format;
        renderingInfo.depthAttachmentFormat = depthFormat;

        vk::GraphicsPipelineCreateInfo pipelineInfo;
        pipelineInfo.pNext = &renderingInfo;

        auto [vertShaderModule, fragShaderModule] = VkShaderCompiler::CreateShaderModules(vertShader, fragShader);

        vk::PipelineShaderStageCreateInfo vertShaderStageInfo;
        vertShaderStageInfo.stage = vk::ShaderStageFlagBits::eVertex;
        vertShaderStageInfo.module = vertShaderModule;
        vertShaderStageInfo.pName = "main";

        vk::PipelineShaderStageCreateInfo fragShaderStageInfo;
        fragShaderStageInfo.stage = vk::ShaderStageFlagBits::eFragment;
        fragShaderStageInfo.module = fragShaderModule;
        fragShaderStageInfo.pName = "main";

        std::array shaderStages{vertShaderStageInfo, fragShaderStageInfo};

        pipelineInfo.stageCount = static_cast<U32>(shaderStages.size());
        pipelineInfo.pStages = shaderStages.data();

        auto attributes = Utils::VertexInputAttributeDesc(info.VBOLayout.Elements, 0, 0);

        std::vector<vk::VertexInputBindingDescription> bindings;

        bindings.emplace_back(Utils::VertexInputBindingDesc(info.VBOLayout, 0, vk::VertexInputRate::eVertex));

        if (!info.InstanceVBOLayout.Elements.empty())
        {
            auto instanceAttributes =
                    Utils::VertexInputAttributeDesc(info.InstanceVBOLayout.Elements, 1, static_cast<U32>(attributes.size()));

            attributes.insert(attributes.end(), instanceAttributes.begin(), instanceAttributes.end());

            bindings.emplace_back(Utils::VertexInputBindingDesc(info.InstanceVBOLayout, 1, vk::VertexInputRate::eInstance));
        }

        vk::PipelineVertexInputStateCreateInfo vertexInput;
        vertexInput.vertexBindingDescriptionCount = static_cast<U32>(bindings.size());
        vertexInput.pVertexBindingDescriptions = bindings.data();
        vertexInput.vertexAttributeDescriptionCount = static_cast<U32>(attributes.size());
        vertexInput.pVertexAttributeDescriptions = attributes.data();

        vk::PipelineInputAssemblyStateCreateInfo inputAssembly;
        inputAssembly.topology = Utils::PipelineInputTypeToTopology(info.InputType);

        vk::PipelineViewportStateCreateInfo viewportState;
        viewportState.viewportCount = 1;
        viewportState.scissorCount = 1;

        vk::PipelineRasterizationStateCreateInfo rasterizationState;
        rasterizationState.depthClampEnable = vk::False;
        rasterizationState.rasterizerDiscardEnable = vk::False;
        rasterizationState.polygonMode = Utils::PipelinePolygonModeToVk(info.PolygonMode);
        rasterizationState.cullMode = Utils::PipelineCullModeToVk(info.CullMode);
        rasterizationState.frontFace = Utils::PipelineFaceToVk(info.FrontFace);
        rasterizationState.depthBiasEnable = vk::False;
        rasterizationState.lineWidth = 1.0f;

        vk::PipelineMultisampleStateCreateInfo multiSampleState;
        multiSampleState.rasterizationSamples = vk::SampleCountFlagBits::e1;
        multiSampleState.sampleShadingEnable = vk::False;

        vk::PipelineColorBlendAttachmentState colorBlendAttachment;
        colorBlendAttachment.blendEnable = vk::False;
        colorBlendAttachment.colorWriteMask = vk::ColorComponentFlagBits::eR | vk::ColorComponentFlagBits::eG |
                                              vk::ColorComponentFlagBits::eB | vk::ColorComponentFlagBits::eA;

        vk::PipelineColorBlendStateCreateInfo colorBlendState;
        colorBlendState.logicOpEnable = vk::False;
        colorBlendState.logicOp = vk::LogicOp::eCopy;
        colorBlendState.attachmentCount = 1;
        colorBlendState.pAttachments = &colorBlendAttachment;

        std::vector dynamicStates = {vk::DynamicState::eViewport, vk::DynamicState::eScissor};
        vk::PipelineDynamicStateCreateInfo dynamicState;
        dynamicState.dynamicStateCount = static_cast<uint32_t>(dynamicStates.size());
        dynamicState.pDynamicStates = dynamicStates.data();

        vk::PipelineDepthStencilStateCreateInfo depthStencil;
        depthStencil.depthTestEnable = info.DepthCompare != PipelineDepthCompare::Disabled;
        depthStencil.depthWriteEnable = info.DepthWrite ? vk::True : vk::False;
        depthStencil.depthCompareOp = info.DepthCompare == PipelineDepthCompare::Less ? vk::CompareOp::eLess : vk::CompareOp::eGreater;
        depthStencil.depthBoundsTestEnable = vk::False;
        depthStencil.stencilTestEnable = vk::False;

        pipelineInfo.pVertexInputState = &vertexInput;
        pipelineInfo.pInputAssemblyState = &inputAssembly;
        pipelineInfo.pViewportState = &viewportState;
        pipelineInfo.pRasterizationState = &rasterizationState;
        pipelineInfo.pMultisampleState = &multiSampleState;
        pipelineInfo.pColorBlendState = &colorBlendState;
        pipelineInfo.pDynamicState = &dynamicState;
        pipelineInfo.pDepthStencilState = &depthStencil;

        pipelineInfo.layout = m_Layout;

        vk::Device d = VkRendererAPI::GetDevice();

        vk::ResultValue<vk::Pipeline> pipelineRes = d.createGraphicsPipeline(VkShaderCompiler::GetPipelineCache(), pipelineInfo);
        ASSERT(pipelineRes.result == vk::Result::eSuccess, "Failed to create graphics pipeline");
        m_Pipeline = pipelineRes.value;

        d.destroyShaderModule(vertShaderModule);
        d.destroyShaderModule(fragShaderModule);
    }
} // namespace Mango::Driver::Vulkan
