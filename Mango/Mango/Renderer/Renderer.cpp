#include "Renderer.hpp"

#include "Mango/Base/Event.hpp"
#include "Mango/Base/Window.hpp"
#include "Mango/Debug/Profile.hpp"
#include "Mango/Graphics/MaterialManager.hpp"
#include "Mango/Graphics/PipelineManager.hpp"
#include "Mango/Main/Engine.hpp"
#include "Mango/Memory/Arena.hpp"
#include "Mango/Renderer/RendererAPI.hpp"
#include "Renderer3D.hpp"

namespace Mango {
    namespace {
        EventConnection<WindowResizedEvent> s_WindowResizedConnection;
    }

    void Renderer::Init(Window* window)
    {
        MANGO_PROFILE_SCOPE()

        RendererAPI::Init(window);

        PipelineManager::Init();
        MaterialManager::Init();

        Renderer3D::Init();

        s_WindowResizedConnection = Engine::GetEventBus().Connect<WindowResizedEvent>([](const WindowResizedEvent& e) {
            RendererAPI::ResizeTarget(e.Window->GetWidth(), e.Window->GetHeight());
            return EventState::Continue;
        });
    }

    void Renderer::Shutdown()
    {
        MANGO_PROFILE_SCOPE()

        s_WindowResizedConnection.Disconnect();

        Renderer3D::Shutdown();

        MaterialManager::Shutdown();
        PipelineManager::Shutdown();

        RendererAPI::Shutdown();
    }

    bool Renderer::BeginFrame()
    {
        if (!RendererAPI::BeginFrame())
            return false;

        MaterialManager::UpdateMaterials();

        return true;
    }

    void Renderer::EndFrame() { RendererAPI::EndFrame(); }

    void Renderer::DrawIndexed(U32 indexCount) { RendererAPI::DrawIndexed(indexCount); }

    void Renderer::SetVertexBuffer(const Shared<VertexBuffer>& vertexBuffer, U32 binding)
    {
        RendererAPI::SetVertexBuffer(vertexBuffer, binding);
    }

    void Renderer::SetIndexBuffer(const Shared<IndexBuffer>& indexBuffer) { RendererAPI::SetIndexBuffer(indexBuffer); }

    void Renderer::SetPipeline(PipelineHandle pipeline) { RendererAPI::SetPipeline(pipeline); }

    void Renderer::WaitIdle() { RendererAPI::WaitIdle(); }

    void Renderer::ResizeTarget(U32 width, U32 height) { RendererAPI::ResizeTarget(width, height); }

    void Renderer::SetAutoPresent(bool present) { RendererAPI::SetAutoPresent(present); }

    Shared<Image>& Renderer::GetTargetImage() { return RendererAPI::GetTargetImage(); }
} // namespace Mango
