#include "VkShaderCompiler.hpp"

#include "Driver/Vulkan/Renderer/VkRendererAPI.hpp"
#include "Mango/Core/Core.hpp"
#include "Mango/Core/Filesystem.hpp"
#include "Mango/Core/Logger.hpp"
#include "Mango/Debug/Profile.hpp"
#include "Mango/Renderer/Light.hpp"

#include <filesystem>
#include <fstream>
#include <shaderc/shaderc.hpp>

namespace Mango::Driver::Vulkan {
    void VkShaderCompiler::Init(Path pipelineCachePath, Path outputDir)
    {
        MANGO_PROFILE_SCOPE()

        s_PipelineCachePath = std::move(pipelineCachePath);
        s_OutputDir = std::move(outputDir);

        if (!FileSystem::Exists(s_PipelineCachePath))
        {
            FileSystem::CreateFile(s_PipelineCachePath);
        }

        File file{s_PipelineCachePath, FileMode::Read};
        USize fileSize = file.GetSize();

        std::vector<char> data(fileSize);
        file.Read(data.data(), fileSize);

        vk::PipelineCacheCreateInfo cacheInfo;
        cacheInfo.initialDataSize = data.size();
        cacheInfo.pInitialData = data.data();

        vk::Device d = VkRendererAPI::GetDevice();
        vk::ResultValue<vk::PipelineCache> cacheRes = d.createPipelineCache(cacheInfo);
        ASSERT(cacheRes.result == vk::Result::eSuccess, "Failed to create pipeline cache");
        m_PipelineCache = cacheRes.value;
    }

    void VkShaderCompiler::Shutdown()
    {
        MANGO_PROFILE_SCOPE()

        if (!m_PipelineCache)
            return;

        vk::Device d = VkRendererAPI::GetDevice();
        vk::ResultValue<std::vector<U8>> dataRes = d.getPipelineCacheData(m_PipelineCache);
        ASSERT(dataRes.result == vk::Result::eSuccess, "Failed to get pipeline cache data");
        auto* data = reinterpret_cast<char*>(dataRes.value.data());
        std::streamsize dataSize = static_cast<std::streamsize>(dataRes.value.size());

        std::ofstream file(s_PipelineCachePath, std::ios::trunc | std::ios::binary);
        ASSERT(file.is_open(), "Failed to open file");

        file.write(data, dataSize);

        d.destroyPipelineCache(m_PipelineCache);
    }

    VkShaderModulePair VkShaderCompiler::CreateShaderModules(const File& vertShader, const File& fragShader)
    {
        MANGO_PROFILE_SCOPE()

        std::vector<U32> vertSpv = Compile(vertShader, shaderc_vertex_shader);
        ASSERT(!vertSpv.empty(), "Shader SPIR-V is empty");
        ASSERT(vertSpv[0] == 0x07230203, "Invalid SPIR-V");

        std::vector<U32> fragSpv = Compile(fragShader, shaderc_fragment_shader);
        ASSERT(!fragSpv.empty(), "Shader SPIR-V is empty");
        ASSERT(fragSpv[0] == 0x07230203, "Invalid SPIR-V");

        return {.VertShaderModule = CreateModule(vertSpv), .FragShaderModule = CreateModule(fragSpv)};
    }

    std::vector<U32> VkShaderCompiler::Compile(const File& shader, shaderc_shader_kind kind)
    {
        MANGO_PROFILE_SCOPE()

        std::string source;
        source.resize(shader.GetSize());
        shader.Read(source.data(), shader.GetSize());

        if (source.size() >= 3 && static_cast<U8>(source[0]) == 0xEF && static_cast<U8>(source[1]) == 0xBB &&
            static_cast<U8>(source[2]) == 0xBF) // UTF-8 BOM
        {
            source.erase(0, 3);
        }

        Path cacheFilePath = FileSystem::GetCacheDirectory() / "Shaders" / shader.GetPath();

        if (!FileSystem::Exists(FileSystem::GetParentPath(cacheFilePath)))
        {
            FileSystem::CreateDirectories(FileSystem::GetParentPath(cacheFilePath));
        }

        if (!FileSystem::Exists(cacheFilePath))
        {
            FileSystem::CreateFile(cacheFilePath);
        }

        File cacheFile{cacheFilePath, FileMode::ReadWrite};
        std::string cacheData;
        cacheData.resize(cacheFile.GetSize());
        cacheFile.Read(cacheData.data(), cacheFile.GetSize());

        if (cacheData.size() >= 3 && static_cast<U8>(cacheData[0]) == 0xEF && static_cast<U8>(cacheData[1]) == 0xBB &&
            static_cast<U8>(cacheData[2]) == 0xBF) // UTF-8 BOM
        {
            cacheData.erase(0, 3);
        }

        Path compiledShaderPath = (FileSystem::GetCacheDirectory() / "Shaders" / shader.GetPath().parent_path() /
                                   FileSystem::GetFileName(shader.GetPath()))
                                          .string() +
                                  ".spv";

        if (source == cacheData && FileSystem::Exists(compiledShaderPath))
        {
            File compiledShaderFile{compiledShaderPath, FileMode::Read};
            std::vector<U32> compiledSource;
            compiledSource.resize(compiledShaderFile.GetSize() / sizeof(U32));
            compiledShaderFile.Read(compiledSource.data(), compiledShaderFile.GetSize());

            return compiledSource;
        }

        shaderc::Compiler compiler;
        shaderc::CompileOptions options;

        options.SetTargetEnvironment(shaderc_target_env_vulkan, shaderc_env_version_vulkan_1_3);
        options.SetOptimizationLevel(shaderc_optimization_level_performance);

        options.AddMacroDefinition("MAX_LIGHTS", std::to_string(LightData::MaxLights));
        options.AddMacroDefinition("LIGHT_DIRECTIONAL", std::to_string(LightComponent::Directional));
        options.AddMacroDefinition("LIGHT_POINT", std::to_string(LightComponent::Point));
        options.AddMacroDefinition("LIGHT_SPOT", std::to_string(LightComponent::Spot));

        shaderc::SpvCompilationResult result =
                compiler.CompileGlslToSpv(source, kind, shader.GetPath().filename().string().c_str(), "main", options);
        if (result.GetCompilationStatus() != shaderc_compilation_status_success)
        {
            Logger::Error("{}", result.GetErrorMessage());
            ASSERT(result.GetCompilationStatus() == shaderc_compilation_status_success, "Failed to compile shader");
        }

        std::vector<U32> buffer{result.begin(), result.end()};

        if (!FileSystem::Exists(compiledShaderPath))
        {
            FileSystem::CreateFile(compiledShaderPath);
        }

        File compiledShaderFile{compiledShaderPath, FileMode::Write};
        compiledShaderFile.Write(buffer.data(), buffer.size() * sizeof(U32));

        cacheFile.Write(source.data(), source.size());

        return buffer;
    }

    vk::ShaderModule VkShaderCompiler::CreateModule(const std::vector<U32>& spv)
    {
        vk::ShaderModuleCreateInfo moduleInfo;
        moduleInfo.codeSize = spv.size() * sizeof(U32);
        moduleInfo.pCode = spv.data();

        vk::ResultValue<vk::ShaderModule> module = VkRendererAPI::GetDevice().createShaderModule(moduleInfo);
        ASSERT(module.result == vk::Result::eSuccess, "Failed to create shader module");
        return module.value;
    }
} // namespace Mango::Driver::Vulkan
