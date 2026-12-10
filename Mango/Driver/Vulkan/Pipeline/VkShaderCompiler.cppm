module;
#include <shaderc/shaderc.h>
#include <vulkan/vulkan.hpp>

export module Mango.Driver.Vulkan:Pipeline.VkShaderCompiler;
import Mango.Core;
import std;

export namespace Mango::Driver::Vulkan {

    struct VkShaderModulePair
    {
        vk::ShaderModule VertShaderModule;
        vk::ShaderModule FragShaderModule;
    };

    class VkShaderCompiler
    {
    public:
        VkShaderCompiler(Path pipelineCache, Path outputDir) = delete;
        ~VkShaderCompiler() = delete;

        VkShaderCompiler(const VkShaderCompiler&) = delete;
        VkShaderCompiler& operator=(const VkShaderCompiler&) = delete;

        VkShaderCompiler(VkShaderCompiler&&) = delete;
        VkShaderCompiler& operator=(VkShaderCompiler&&) = delete;

        static void Init(Path pipelineCachePath, Path outputDir);
        static void Shutdown();

        static VkShaderModulePair CreateShaderModules(const File& vertShader, const File& fragShader);
        static vk::PipelineCache GetPipelineCache() { return m_PipelineCache; }

    private:
        static std::vector<U32> Compile(const File& shader, shaderc_shader_kind kind);
        static vk::ShaderModule CreateModule(const std::vector<U32>& spv);

    private:
        inline static Path s_PipelineCachePath;
        inline static Path s_OutputDir;

        inline static vk::PipelineCache m_PipelineCache;
    };
} // namespace Mango::Driver::Vulkan
