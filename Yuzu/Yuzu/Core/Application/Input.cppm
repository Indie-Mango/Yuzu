module;
#include <SDL3/SDL.h>

export module Yuzu.Core:Application.Input;
import :Application.InputCodes;
import :Math;

export namespace Yuzu {
    struct Input
    {
    public:
        Input() = delete;
        ~Input() = delete;

        Input(const Input& other) = delete;
        Input& operator=(const Input& other) = delete;

        Input(Input&& other) = delete;
        Input& operator=(Input&& other) = delete;

        static bool Down(Key::Code key) { return s_Keys[Key::ToScancode(key)]; }
        static bool Pressed(Key::Code key) { return !s_LastKeys[Key::ToScancode(key)] && s_Keys[Key::ToScancode(key)]; }
        static bool Released(Key::Code key) { return s_LastKeys[Key::ToScancode(key)] && !s_Keys[Key::ToScancode(key)]; }
        static bool Changed(Key::Code key) { return s_LastKeys[Key::ToScancode(key)] != s_Keys[Key::ToScancode(key)]; }

        static bool Down(Mouse::Button button) { return s_MouseButtons & SDL_BUTTON_MASK(button); }

        static bool Pressed(Mouse::Button button)
        {
            return !(s_LastMouseButtons & SDL_BUTTON_MASK(button)) && (s_MouseButtons & SDL_BUTTON_MASK(button));
        }

        static bool Released(Mouse::Button button)
        {
            return (s_LastMouseButtons & SDL_BUTTON_MASK(button)) && !(s_MouseButtons & SDL_BUTTON_MASK(button));
        }

        static bool Changed(Mouse::Button button)
        {
            return (s_LastMouseButtons & SDL_BUTTON_MASK(button)) != (s_MouseButtons & SDL_BUTTON_MASK(button));
        }

        static Math::Vec2 GetMousePosition() { return s_MousePosition; }
        static Math::Vec2 GetLastMousePosition() { return s_LastMousePosition; }
        static bool MouseMoved() { return s_MousePosition != s_LastMousePosition; }

    private:
        static void UpdateLastInput()
        {
            if (s_Keys)
            {
                memcpy(s_LastKeys, s_Keys, SDL_SCANCODE_COUNT);
            }

            if (s_MouseButtons)
            {
                s_LastMouseButtons = s_MouseButtons;
            }

            s_LastMousePosition = s_MousePosition;
        }

        static void ValidatePointers()
        {
            s_Keys = SDL_GetKeyboardState(nullptr);

            s_MouseButtons = SDL_GetMouseState(&s_MousePosition.X, &s_MousePosition.Y);
        }

    private:
        inline static const bool* s_Keys = nullptr;
        inline static bool s_LastKeys[SDL_SCANCODE_COUNT]{};

        inline static SDL_MouseButtonFlags s_MouseButtons = 0;
        inline static SDL_MouseButtonFlags s_LastMouseButtons = 0;

        inline static Math::Vec2 s_MousePosition;
        inline static Math::Vec2 s_LastMousePosition;

        friend struct SDLContext;
    };
} // namespace Yuzu
