#pragma once
#include "Mango/Base/Event.hpp"
#include "Mango/Common/CommonTypes.hpp"
#include "Mango/Memory/Arena.hpp"
#include "Mango/Memory/Smart.hpp"

namespace Mango {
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

        static void SetVertexBuffer(const Shared<VertexBuffer>& vertexBuffer);
        static void SetIndexBuffer(const Shared<IndexBuffer>& indexBuffer);
        static void SetPipeline(PipelineHandle pipeline);

        static void WaitIdle();

        static void OnWindowResize(const Window* window);
    };
} // namespace Mango
