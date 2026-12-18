module;
#include <GLFW/glfw3.h>

export module Mango.Core:Application.Window;
import :Application.InputCodes;
import :Common;
import :Math;
import std;

export namespace Mango {
    struct WindowInfo
    {
        std::string Title = "Mango";
        U32 Width = 1280, Height = 720;
    };

    enum class MouseMode : U8
    {
        Normal,
        Disabled
    };

    class Window
    {
    public:
        Window(const WindowInfo& info);
        ~Window();

        Window(const Window&) = delete;
        Window operator=(const Window&) = delete;

        Window(Window&&) = delete;
        Window& operator=(Window&&) = delete;

        bool IsKeyPressed(Key::Code key) const;
        bool IsMouseButtonPressed(Mouse::Button button) const;
        Math::Vec2 GetMousePos() const;

        void SetMouseMode(MouseMode mode) const;

        MouseMode GetMouseMode() const;

        const std::string& GetTitle() { return m_Data.Title; }
        void SetTitle(const std::string& title);

        U32 GetWidth() const { return m_Data.Width; }
        U32 GetHeight() const { return m_Data.Height; }
        Math::Vec2 GetSize() const { return Math::Vec2{static_cast<F32>(m_Data.Width), static_cast<F32>(m_Data.Height)}; }

        void SetWidth(U32 width);
        void SetHeight(U32 height);
        void SetSize(U32 width, U32 height);

        void SetPos(S32 xPos, S32 yPos);

        void Close() const;
        bool IsOpen() const { return m_Data.Open; }
        bool IsFocused() const { return m_Data.Focused; }

        bool IsMinimized() const { return m_Data.Minimized; }
        bool CanRender() const { return !(m_Data.Minimized || m_Data.Width == 0 || m_Data.Height == 0); }

        GLFWwindow* GetNativeWindow() const;

    private:
        void SetEventCallbackFunctions() const;

    private:
        GLFWwindow* m_Window = nullptr;

        struct Data
        {
            Window* Self = nullptr;

            std::string Title;

            U32 Width, Height;
            S32 XPos = 0, YPos = 0;

            bool Open = true;
            bool Focused = true;
            bool Minimized = false;

            Data(const WindowInfo& info) : Title(info.Title), Width(info.Width), Height(info.Height) {}
        };

        Data m_Data;
    };

    struct WindowContext
    {
        static bool Create();
        static void Destroy();

        static void PollEvents();
    };

    struct WindowClosedEvent
    {
        Mango::Window* Window;
    };

    struct WindowMovedEvent
    {
        Mango::Window* Window;
    };

    struct WindowResizedEvent
    {
        Mango::Window* Window;
    };

    struct WindowFocusedEvent
    {
        Mango::Window* Window;
    };

    struct WindowMinimizedEvent
    {
        Mango::Window* Window;
    };
} // namespace Mango
