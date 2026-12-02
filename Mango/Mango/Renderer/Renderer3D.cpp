#include "Renderer3D.hpp"

#include "Mango/Graphics/IndexBuffer.hpp"
#include "Mango/Graphics/MaterialManager.hpp"
#include "Mango/Graphics/Pipeline.hpp"
#include "Mango/Graphics/PipelineManager.hpp"
#include "Mango/Resource/ResourceManager.hpp"

namespace Mango {
    namespace {
        PipelineHandle s_PbrPipeline;

        Texture s_WhiteSrgbTexture;
        Texture s_WhiteTexture;
        Texture s_DefaultNormalTexture;
        Texture s_BlackSrgbTexture;

        Texture CreateDefaultTexture(U8 r, U8 g, U8 b, U8 a, ImageFormat format)
        {
            U8 pixels[4] = {r, g, b, a};

            Picture picture{1u, 1u, 4u, reinterpret_cast<std::byte*>(pixels), format};

            return {&picture};
        }
    } // namespace

    void Renderer3D::Init()
    {
        VertexBufferLayout vertexBufferLayout{{ShaderDataType::Float3, ShaderDataType::Float3, ShaderDataType::Float2}};

        PipelineLayout pipelineLayout{
                .DescriptorSets = {
                        // Set 0: Renderer / Scene
                        {.Descriptors =
                                 {
                                         {.Binding = 0, .Type = PipelineDescriptorType::UniformBuffer}, // Camera

                                         {.Binding = 1, .Type = PipelineDescriptorType::UniformBuffer}, // Object / Model

                                         {.Binding = 2, .Type = PipelineDescriptorType::UniformBuffer}, // Lights
                                 },
                         .Set = 0,
                         .Stage = PipelineStage::All},

                        // Set 1: Material
                        {.Descriptors =
                                 {
                                         {.Binding = 0, .Type = PipelineDescriptorType::UniformBuffer}, // Material PBR properties

                                         {.Binding = 1, .Type = PipelineDescriptorType::Texture}, // Base color

                                         {.Binding = 2, .Type = PipelineDescriptorType::Texture}, // Metallic / Roughness

                                         {.Binding = 3, .Type = PipelineDescriptorType::Texture}, // Normal map

                                         {.Binding = 4, .Type = PipelineDescriptorType::Texture}, // Occlusion

                                         {.Binding = 5, .Type = PipelineDescriptorType::Texture}, // Emissive
                                 },
                         .Set = 1,
                         .Stage = PipelineStage::Fragment}}};

        PipelineInfo pipelineInfo;
        pipelineInfo.VertexBufferLayout = vertexBufferLayout;
        pipelineInfo.PipelineLayout = pipelineLayout;

        File vertShaderFile{"Assets/Shaders/pbr.vert", FileMode::Read};
        File fragShaderFile{"Assets/Shaders/pbr.frag", FileMode::Read};
        s_PbrPipeline = PipelineManager::CreatePipeline(pipelineInfo, vertShaderFile, fragShaderFile);

        s_WhiteSrgbTexture = CreateDefaultTexture(255, 255, 255, 255, ImageFormat::RGBA8Srgb);
        s_WhiteTexture = CreateDefaultTexture(255, 255, 255, 255, ImageFormat::RGBA8Unorm);
        s_DefaultNormalTexture = CreateDefaultTexture(128, 128, 255, 255, ImageFormat::RGBA8Unorm);
        s_BlackSrgbTexture = CreateDefaultTexture(0, 0, 0, 255, ImageFormat::RGBA8Srgb);
    }

    void Renderer3D::Shutdown()
    {
        s_WhiteSrgbTexture.~Texture();
        s_WhiteTexture.~Texture();
        s_DefaultNormalTexture.~Texture();
        s_BlackSrgbTexture.~Texture();
        
        PipelineManager::Release(s_PbrPipeline);
    }

    void Renderer3D::DrawList(std::span<const Renderable3D> list)
    {
        for (auto& r : list)
        {
            if (!ResourceManager::IsValid(r.Resource) || !ResourceManager::IsResourceLoaded(r.Resource))
                continue;

            auto* mesh = reinterpret_cast<Mesh*>(ResourceManager::ToRaw(r.Resource));

            if (mesh->SubMeshes.size() <= r.SubmeshIdx)
                continue;

            MaterialManager::Bind(r.Material);

            Renderer::SetVertexBuffer(mesh->SubMeshes[r.SubmeshIdx].VertexBuffer);
            Renderer::SetIndexBuffer(mesh->SubMeshes[r.SubmeshIdx].IndexBuffer);

            Renderer::DrawIndexed(mesh->SubMeshes[r.SubmeshIdx].IndexBuffer->GetIndexCount());
        }
    }

    void Renderer3D::SetDefaultMaterialTextures(MaterialHandle material)
    {
        MaterialManager::SetTexture(material, 1, 1, s_WhiteSrgbTexture);
        MaterialManager::SetTexture(material, 1, 2, s_WhiteTexture);
        MaterialManager::SetTexture(material, 1, 3, s_DefaultNormalTexture);
        MaterialManager::SetTexture(material, 1, 4, s_WhiteTexture);
        MaterialManager::SetTexture(material, 1, 5, s_BlackSrgbTexture);
    }

    PipelineHandle Renderer3D::GetPbrPipeline() { return s_PbrPipeline; }
} // namespace Mango
