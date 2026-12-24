module;
#include <SDL3/SDL.h>

export module Yuzu.Core:Renderer.RendererContext;
import :Debug.Check;

export namespace Yuzu {
    struct RendererContext
    {
        SDL_GPUDevice* Device = nullptr;
        SDL_Window* Window;

        RendererContext(SDL_Window* window) : Window(window)
        {
            Device = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV, YUZU_DEBUG_BUILD, nullptr);
            Assert([&]() { return Device; }, "Failed to create SDL GPU device");

            bool claim = SDL_ClaimWindowForGPUDevice(Device, Window);
            Assert([&]() { return claim; }, "Failed to claim window for SDL GPU device");
        }

        ~RendererContext()
        {
            SDL_ReleaseWindowFromGPUDevice(Device, Window);
            SDL_DestroyGPUDevice(Device);
            Device = nullptr;
        }

        bool IsValid() const { return Device; }
    };
} // namespace Yuzu
