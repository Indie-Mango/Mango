#pragma once
#include "Renderer.hpp"

#include <span>

namespace Mango {
    struct Renderable3D
    {
        ResourceHandle Resource = 0;
        U32 SubmeshIdx = 0;
        MaterialHandle Material = 0;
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

        static void DrawList(std::span<const Renderable3D> list);

        static void SetDefaultMaterialTextures(MaterialHandle material);
        static PipelineHandle GetPbrPipeline();
    };
} // namespace Mango
