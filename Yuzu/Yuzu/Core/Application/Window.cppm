module;
#include <SDL3/SDL.h>

export module Yuzu.Core:Application.Window;
import :Common;
import :Memory.Smart;
import :Math;
import :Renderer.RendererContext;

import std;

export namespace Yuzu {
    struct WindowCreateInfo
    {
        std::string Title = "Yuzu";
        U32 Width = 1280, Height = 720;
    };

    class Window
    {
    public:
        explicit Window(const WindowCreateInfo& info);
        ~Window();

        void Close();

        bool IsFocused() const { return SDL_GetWindowFlags(m_Window) & SDL_WINDOW_INPUT_FOCUS; }

        std::string GetTitle() const { return SDL_GetWindowTitle(m_Window); }
        void SetTitle(const std::string& title) const { SDL_SetWindowTitle(m_Window, title.c_str()); }

        Math::IVec2 GetSize() const
        {
            Math::IVec2 size;
            SDL_GetWindowSize(m_Window, &size.X, &size.Y);
            return size;
        }

        RendererContext* GetRendererContext() const { return m_RendererContext.Raw(); }

    private:
        SDL_Window* m_Window;
        Unique<RendererContext> m_RendererContext;
        bool m_Open = false;
    };

    struct WindowClosedEvent
    {
        Weak<Window> Window;
    };

    struct WindowMovedEvent
    {
        Weak<Window> Window;
    };

    struct WindowResizedEvent
    {
        Weak<Window> Window;
    };

    struct WindowFocusedEvent
    {
        Weak<Window> Window;
    };

    struct WindowMinimizedEvent
    {
        Weak<Window> Window;
    };

    struct WindowMaximizedEvent
    {
        Weak<Window> Window;
    };
} // namespace Yuzu
