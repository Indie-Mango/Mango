#pragma once
#include "Mango/Common/CommonTypes.hpp"

namespace Mango {
    class Engine;
    class Renderer;

    class Application
    {
    public:
        virtual ~Application() = default;

        virtual void Update(F32 ts) = 0;
        virtual void Render(F32 ts) const = 0;
        virtual void ImGuiRender(F32 ts) = 0;

        bool IsRunning() const { return m_Running; }

    protected:
        bool m_Running = true;
    };
} // namespace Mango
