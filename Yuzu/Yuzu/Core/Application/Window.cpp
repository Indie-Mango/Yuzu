module;
#include <SDL3/SDL.h>

module Yuzu.Core;

namespace Yuzu {
    Window::Window(const WindowCreateInfo& info)
    {
        m_Window = SDL_CreateWindow(info.Title.c_str(), info.Width, info.Height, 0);
        m_RendererContext = Unique<RendererContext>::Create(m_Window);
        m_Open = true;
    }

    Window::~Window() { Close(); }

    void Window::Close()
    {
        if (m_Window)
        {
            m_RendererContext.Reset();
            SDL_DestroyWindow(m_Window);
            m_Window = nullptr;
            m_Open = false;
        }
    }
} // namespace Yuzu
