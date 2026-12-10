#include "Renderer3D.hpp"

#include "Mango/Graphics/IndexBuffer.hpp"
#include "Mango/Graphics/MaterialManager.hpp"
#include "Mango/Graphics/Pipeline.hpp"
#include "Mango/Graphics/PipelineManager.hpp"
#include "Mango/Graphics/UniformBuffer.hpp"
#include "Mango/Renderer/Light.hpp"
#include "Mango/Resource/ResourceManager.hpp"
#include "Mango/Scene/Camera3D.hpp"
#include "Mango/Scene/Component.hpp"
#include "Mango/Scene/Entity.hpp"

namespace Mango {
    namespace {
        PipelineHandle s_PbrPipeline;

        Shared<UniformBuffer> s_CameraUniformBuffer;
        Shared<UniformBuffer> s_LightUniformBuffer;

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
        VertexBufferLayout vboLayout{{ShaderDataType::Float3, ShaderDataType::Float3, ShaderDataType::Float2}};

        VertexBufferLayout instanceVBOLayout{
                {ShaderDataType::Float4, ShaderDataType::Float4, ShaderDataType::Float4, ShaderDataType::Float4}};

        PipelineLayout pipelineLayout{
                .DescriptorSets = {
                        // Set 0: Renderer / Scene
                        {.Descriptors =
                                 {
                                         {.Binding = 0, .Type = PipelineDescriptorType::UniformBuffer}, // Camera

                                         {.Binding = 1, .Type = PipelineDescriptorType::UniformBuffer}, // Lights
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
        pipelineInfo.VBOLayout = vboLayout;
        pipelineInfo.InstanceVBOLayout = instanceVBOLayout;
        pipelineInfo.PipelineLayout = pipelineLayout;

        File vertShaderFile{"Assets/Shaders/pbr.vert", FileMode::Read};
        File fragShaderFile{"Assets/Shaders/pbr.frag", FileMode::Read};
        s_PbrPipeline = PipelineManager::CreatePipeline(pipelineInfo, vertShaderFile, fragShaderFile);

        s_CameraUniformBuffer = UniformBuffer::Create(sizeof(CameraData));
        s_LightUniformBuffer = UniformBuffer::Create(sizeof(LightData));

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

        s_CameraUniformBuffer.Reset();
        s_LightUniformBuffer.Reset();

        PipelineManager::Release(s_PbrPipeline);
    }

    void Renderer3D::DrawMesh(const MeshComponent& mesh)
    {
        if (!ResourceManager::IsValid(mesh.Resource) || !ResourceManager::IsResourceLoaded(mesh.Resource))
            return;

        auto* meshResource = reinterpret_cast<Mesh*>(ResourceManager::ToRaw(mesh.Resource));

        if (meshResource->SubMeshes.size() <= mesh.SubMeshIdx)
            return;

        MaterialManager::Bind(mesh.Material);

        Renderer::SetVertexBuffer(meshResource->SubMeshes[mesh.SubMeshIdx].VertexBuffer, 0);
        Renderer::SetIndexBuffer(meshResource->SubMeshes[mesh.SubMeshIdx].IndexBuffer);

        Renderer::SetVertexBuffer(mesh.ModelVBO, 1);

        Renderer::DrawIndexed(meshResource->SubMeshes[mesh.SubMeshIdx].IndexBuffer->GetIndexCount());
    }

    void Renderer3D::DrawScene(Scene& scene, Camera3D& camera)
    {
        camera.Update();

        CameraData cameraData{
                .View = camera.GetViewMatrix(), .Projection = camera.GetProjectionMatrix(), .CameraPosition = {camera.Position, 0.0f}};
        s_CameraUniformBuffer->Write(&cameraData, sizeof(CameraData));

        auto lightComponents = scene.View<LightComponent>();

        LightData lightData;
        lightData.LightCount.x = static_cast<int>(lightComponents.size());

        U32 lightIdx = 0;
        for (auto& e : scene.View<LightComponent>())
        {
            ASSERT(lightIdx < LightData::MaxLights, "Too many lights in scene");
            lightData.Lights[lightIdx] = scene.GetComponent<LightComponent>(e);

            lightIdx++;
        }

        s_LightUniformBuffer->Write(&lightData, sizeof(lightData));

        for (entt::entity e : scene.View<MeshComponent, TransformComponent>())
        {
            Entity entity{e, &scene};
            if (!entity.GetComponent<IDComponent>().Enabled)
                continue;

            auto& mc = entity.GetComponent<MeshComponent>();
            const SubMesh& subMesh = reinterpret_cast<Mesh*>(ResourceManager::ToRaw(mc.Resource))->SubMeshes[mc.SubMeshIdx];

            if (!mc.ModelVBO.Raw())
            {
                VertexBufferLayout ModelVBOLayout{ShaderDataType::Float4, ShaderDataType::Float4, ShaderDataType::Float4,
                                                  ShaderDataType::Float4};

                mc.ModelVBO = VertexBuffer::Create(ModelVBOLayout, 1, nullptr);
            }

            glm::mat4 transform = scene.GetWorldTransform(e) * subMesh.Model; // TODO: Set MeshComponent entity transform to submesh.Model
            mc.ModelVBO->SetData(glm::value_ptr(transform));

            DrawMesh(mc);
        }
    }

    void Renderer3D::InitMaterialUniformBuffers(MaterialHandle material)
    {
        MaterialManager::SetUniformBuffer(material, 0, 0, s_CameraUniformBuffer);
        MaterialManager::SetUniformBuffer(material, 0, 1, s_LightUniformBuffer);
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
