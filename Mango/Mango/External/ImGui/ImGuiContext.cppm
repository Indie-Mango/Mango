module;
#include <imgui.h>

export module Mango.External:ImGuiContext;
import Mango.Core;
import std;

export namespace Mango {
    class ImGuiContext
    {
    public:
        static ImGuiContext* Create(const Window* window);
        virtual ~ImGuiContext();

        ImGuiContext(const ImGuiContext&) = delete;
        ImGuiContext& operator=(const ImGuiContext&) = delete;

        ImGuiContext(ImGuiContext&&) = delete;
        ImGuiContext& operator=(ImGuiContext&&) = delete;

        virtual void BeginFrame() = 0;
        virtual void EndFrame() = 0;

        static ImFont* DefaultFont();
        static ImFont* BoldFont();
        static ImFont* SmallFont();

    protected:
        ImGuiContext();
    };
} // namespace Mango
