#pragma once
#include "Mango/Renderer/Renderer.hpp"
#include "Mango/Scene/Camera3D.hpp"
#include "Mango/Scene/Scene.hpp"

namespace Mango {
    struct MeshComponent
    {
        ResourceHandle Resource = 0;
        U32 SubMeshIdx = 0;
        MaterialHandle Material = 0;
        
        Shared<VertexBuffer> ModelVBO;
    };

    class Renderer3D
    {
    public:
        Renderer3D() = delete;
        ~Renderer3D() = delete;

        Renderer3D(const Renderer3D&) = delete;
        Renderer3D& operator=(const Renderer3D&) = delete;

        Renderer3D(Renderer3D&&) = delete;
        Renderer3D& operator=(Renderer3D&&) = delete;

        static void Init();
        static void Shutdown();

        static void DrawMesh(const MeshComponent& mesh);
        static void DrawScene(Scene& scene, Camera3D& camera);

        static void InitMaterialUniformBuffers(MaterialHandle material);
        static void SetDefaultMaterialTextures(MaterialHandle material);
        static PipelineHandle GetPbrPipeline();
    };

    struct alignas(16) CameraData
    {
        glm::mat4 View{1.0f};
        glm::mat4 Projection{1.0f};
        glm::vec4 CameraPosition{};
    };
} // namespace Mango
