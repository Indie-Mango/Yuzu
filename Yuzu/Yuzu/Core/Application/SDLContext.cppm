module;
#include <SDL3/SDL.h>

export module Yuzu.Core:Application.SDLContext;
import :Debug.Check;
import :Application.Event;
import :Application.Window;
import :Application.Input;

export namespace Yuzu {
    struct SDLContext
    {
        static void Init()
        {
            s_Initialized = SDL_Init(SDL_INIT_EVENTS | SDL_INIT_VIDEO | SDL_INIT_AUDIO);
            Assert([&]() { return s_Initialized; });
        }

        static void Shutdown()
        {
            SDL_Quit();
            s_Initialized = false;
        }

        static void PollEvents(EventBus& eventBus, const Weak<Window>& window)
        {
            Input::UpdateLastInput();
            
            SDL_Event e;
            while (SDL_PollEvent(&e))
            {
                switch (e.type)
                {
                    case SDL_EVENT_QUIT:
                        eventBus.Emit<WindowClosedEvent>({window});
                        break;
                    case SDL_EVENT_WINDOW_MOVED:
                        eventBus.Emit<WindowMovedEvent>({window});
                        break;
                    case SDL_EVENT_WINDOW_RESIZED:
                        eventBus.Emit<WindowResizedEvent>({window});
                        break;
                    case SDL_EVENT_WINDOW_FOCUS_GAINED:
                    case SDL_EVENT_WINDOW_FOCUS_LOST:
                        eventBus.Emit<WindowFocusedEvent>({window});
                        break;
                    case SDL_EVENT_WINDOW_MINIMIZED:
                        eventBus.Emit<WindowMinimizedEvent>({window});
                        break;
                    case SDL_EVENT_WINDOW_MAXIMIZED:
                        eventBus.Emit<WindowMaximizedEvent>({window});
                        break;

                    default:;
                }
            }
            
            Input::ValidatePointers();
        }

    private:
        inline static bool s_Initialized = false;
    };
} // namespace Yuzu
