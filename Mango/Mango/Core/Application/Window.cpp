module;
#include "Mango/Core/Debug/Profile.hpp"
#include "Mango/Core/Macro/Macro.hpp"
#include <GLFW/glfw3.h>

module Mango.Core;
import std;
import Mango.Main;

namespace Mango {
    Window::Window(const WindowInfo& info) : m_Data(info)
    {
        MANGO_PROFILE_SCOPE()

        m_Data.Self = this;

        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
        m_Window = glfwCreateWindow(static_cast<int>(m_Data.Width), static_cast<int>(m_Data.Height), m_Data.Title.c_str(), nullptr,
                                    nullptr);

        ASSERT(m_Window, "Failed to create window");

        glfwGetWindowPos(m_Window, &m_Data.XPos, &m_Data.YPos);
        glfwSetWindowUserPointer(m_Window, &m_Data);

        SetEventCallbackFunctions();
    }

    Window::~Window()
    {
        MANGO_PROFILE_SCOPE()

        if (m_Data.Open)
        {
            Close();
        }
    }

    bool Window::IsKeyPressed(Key::Code key) const { return glfwGetKey(m_Window, key); }

    bool Window::IsMouseButtonPressed(Mouse::Button button) const { return glfwGetMouseButton(m_Window, button); }

    Math::Vec2 Window::GetMousePos() const
    {
        Math::Vec<F64, 2> pos;
        glfwGetCursorPos(m_Window, &pos.X, &pos.Y);
        return Math::Vec2{static_cast<F32>(pos.X), static_cast<F32>(pos.Y)};
    }

    void Window::SetMouseMode(MouseMode mode) const
    {
        glfwSetInputMode(m_Window, GLFW_CURSOR, mode == MouseMode::Normal ? GLFW_CURSOR_NORMAL : GLFW_CURSOR_DISABLED);
    }

    MouseMode Window::GetMouseMode() const
    {
        return glfwGetInputMode(m_Window, GLFW_CURSOR) == GLFW_CURSOR_NORMAL ? MouseMode::Normal : MouseMode::Disabled;
    }

    void Window::SetTitle(const std::string& title)
    {
        m_Data.Title = title;
        glfwSetWindowTitle(m_Window, m_Data.Title.c_str());
    }

    void Window::SetWidth(U32 width)
    {
        m_Data.Width = width;
        glfwSetWindowSize(m_Window, static_cast<int>(m_Data.Width), static_cast<int>(m_Data.Height));
    }

    void Window::SetHeight(U32 height)
    {
        m_Data.Height = height;
        glfwSetWindowSize(m_Window, static_cast<int>(m_Data.Width), static_cast<int>(m_Data.Height));
    }

    void Window::SetSize(U32 width, U32 height)
    {
        m_Data.Width = width;
        m_Data.Height = height;
        glfwSetWindowSize(m_Window, static_cast<int>(m_Data.Width), static_cast<int>(m_Data.Height));
    }

    void Window::SetPos(S32 xPos, S32 yPos)
    {
        m_Data.XPos = xPos;
        m_Data.YPos = yPos;
        glfwSetWindowPos(m_Window, m_Data.XPos, m_Data.YPos);
    }

    void Window::Close() const
    {
        MANGO_PROFILE_SCOPE()

        glfwDestroyWindow(m_Window);
    }

    GLFWwindow* Window::GetNativeWindow() const { return m_Window; }

    void Window::SetEventCallbackFunctions() const
    {
        glfwSetWindowCloseCallback(m_Window, [](GLFWwindow* window) {
            auto* data = static_cast<Data*>(glfwGetWindowUserPointer(window));
            data->Open = false;
            Engine::GetEventBus().Emit(WindowClosedEvent{});
        });

        glfwSetWindowPosCallback(m_Window, [](GLFWwindow* window, int xPos, int yPos) {
            auto* data = static_cast<Data*>(glfwGetWindowUserPointer(window));
            data->XPos = xPos;
            data->YPos = yPos;
            Engine::GetEventBus().Emit(WindowMovedEvent{data->Self});
        });

        glfwSetFramebufferSizeCallback(m_Window, [](GLFWwindow* window, int width, int height) {
            auto* data = static_cast<Data*>(glfwGetWindowUserPointer(window));
            data->Width = width;
            data->Height = height;
            Engine::GetEventBus().Emit(WindowResizedEvent{data->Self});
        });

        glfwSetWindowFocusCallback(m_Window, [](GLFWwindow* window, int focused) {
            auto* data = static_cast<Data*>(glfwGetWindowUserPointer(window));
            data->Focused = focused;
            Engine::GetEventBus().Emit(WindowFocusedEvent{data->Self});
        });

        glfwSetWindowIconifyCallback(m_Window, [](GLFWwindow* window, int iconified) {
            auto* data = static_cast<Data*>(glfwGetWindowUserPointer(window));
            data->Minimized = iconified;
            Engine::GetEventBus().Emit(WindowMinimizedEvent{data->Self});
        });
    }

    bool WindowContext::Create()
    {
        MANGO_PROFILE_SCOPE()

        return glfwInit();
    }

    void WindowContext::Destroy()
    {
        MANGO_PROFILE_SCOPE()

        glfwTerminate();
    }

    void WindowContext::PollEvents() { glfwPollEvents(); }
} // namespace Mango
