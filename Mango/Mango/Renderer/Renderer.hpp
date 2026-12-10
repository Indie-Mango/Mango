#pragma once
#include "Mango/Base/Event.hpp"
#include "Mango/Common/CommonTypes.hpp"
#include "Mango/Memory/Arena.hpp"
#include "Mango/Memory/Smart.hpp"

namespace Mango {
    class Image;
    class IndexBuffer;
    class VertexBuffer;
    class Window;

    class Renderer
    {
    public:
        Renderer() = delete;
        ~Renderer() = default;

        Renderer(const Renderer&) = delete;
        Renderer& operator=(const Renderer&) = delete;

        Renderer(Renderer&&) = delete;
        Renderer& operator=(Renderer&&) = delete;

        static void Init(Window* window);
        static void Shutdown();

        static bool BeginFrame();
        static void EndFrame();

        static void DrawIndexed(U32 indexCount);

        static void SetVertexBuffer(const Shared<VertexBuffer>& vertexBuffer, U32 binding);
        static void SetIndexBuffer(const Shared<IndexBuffer>& indexBuffer);
        static void SetPipeline(PipelineHandle pipeline);

        static void WaitIdle();

        static void ResizeTarget(U32 width, U32 height);

        static void SetAutoPresent(bool present);
        static Shared<Image>& GetTargetImage();
    };
} // namespace Mango
