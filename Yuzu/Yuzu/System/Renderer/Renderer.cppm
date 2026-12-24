module;
#include <SDL3/SDL.h>

export module Yuzu.System.Renderer;
export import :GPUBuffer;

import Yuzu.Core;

export namespace Yuzu::Renderer {
    void BeginFrame();
    void EndFrame();

    bool CanRender();
    
    SDL_GPURenderPass* AcquirePass();

    void Copy(const std::function<void()>& copy);
    bool IsCopying();
    SDL_GPUCopyPass* GetCopyPass();

    void SetContext(const Shared<Window>& window);
    RendererContext* GetContext();
} // namespace Yuzu::Renderer
