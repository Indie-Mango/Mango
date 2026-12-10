#pragma once
#include "Mango/Common/CommonTypes.hpp"
#include "Mango/Graphics/IndexBuffer.hpp"
#include "Mango/Graphics/VertexBuffer.hpp"
#include "Mango/Memory/Arena.hpp"

#include <inttypes.h>

namespace Mango {
    class Image;
    class Window;

    class RendererAPI
    {
    public:
        RendererAPI() = delete;
        ~RendererAPI() = default;

        RendererAPI(const RendererAPI&) = delete;
        RendererAPI& operator=(const RendererAPI&) = delete;

        RendererAPI(RendererAPI&&) = delete;
        RendererAPI& operator=(RendererAPI&&) = delete;

        static void Init(Window* window);
        static void Shutdown();

        static bool BeginFrame();
        static void EndFrame();

        static void DrawIndexed(U32 indexCount);

        static void SetVertexBuffer(const Shared<VertexBuffer>& vertexBuffer, U32 binding);
        static void SetIndexBuffer(const Shared<IndexBuffer>& indexBuffer);
        static void SetPipeline(U64 pipeline);

        static void WaitIdle();

        static void ResizeTarget(U32 width, U32 height);

        static void SetAutoPresent(bool present);
        static Shared<Image>& GetTargetImage();
    };
} // namespace Mango
