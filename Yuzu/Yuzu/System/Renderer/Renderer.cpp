module;
#include <SDL3/SDL.h>

module Yuzu.System.Renderer;
import Yuzu.Core;

namespace Yuzu {
    namespace {
        struct RendererData
        {
            RendererContext* RendererContext = nullptr;
            SDL_GPUCommandBuffer* Cmd = nullptr;
            SDL_GPUCommandBuffer* CopyCmd = nullptr;
            SDL_GPUTexture* Swap = nullptr;
            SDL_GPURenderPass* Pass = nullptr;
            SDL_GPUCopyPass* CopyPass = nullptr;
        };

        RendererData s_Data;
    } // namespace

    void Renderer::BeginFrame()
    {
        s_Data.Cmd = SDL_AcquireGPUCommandBuffer(s_Data.RendererContext->Device);

        if (!SDL_WaitAndAcquireGPUSwapchainTexture(s_Data.Cmd, s_Data.RendererContext->Window, &s_Data.Swap, nullptr, nullptr))
            AssertFail("Failed to acquire swapchain texture");

        if (s_Data.Swap)
        {
            SDL_GPUColorTargetInfo target{};
            target.texture = s_Data.Swap; // TODO: Target texture
            target.clear_color = {0.8f, 0.1f, 0.4f, 1.0f};
            target.load_op = SDL_GPU_LOADOP_CLEAR;
            target.store_op = SDL_GPU_STOREOP_STORE;

            s_Data.Pass = SDL_BeginGPURenderPass(s_Data.Cmd, &target, 1, nullptr);
        }
    }

    void Renderer::EndFrame()
    {
        if (s_Data.Swap)
        {
            SDL_EndGPURenderPass(s_Data.Pass);
        }

        SDL_SubmitGPUCommandBuffer(s_Data.Cmd);

        s_Data.Pass = nullptr;
        s_Data.Swap = nullptr;
        s_Data.Cmd = nullptr;
    }

    bool Renderer::CanRender() { return s_Data.Swap; }

    SDL_GPURenderPass* Renderer::AcquirePass()
    {
        ContractAssert([&]() { return s_Data.Pass; }, "Must be rendering to acquire pass");

        return s_Data.Pass;
    }

    void Renderer::Copy(const std::function<void()>& copy)
    {
        s_Data.CopyCmd = SDL_AcquireGPUCommandBuffer(s_Data.RendererContext->Device);
        s_Data.CopyPass = SDL_BeginGPUCopyPass(s_Data.CopyCmd);

        copy();

        SDL_EndGPUCopyPass(s_Data.CopyPass);
        SDL_SubmitGPUCommandBuffer(s_Data.CopyCmd);

        s_Data.CopyPass = nullptr;
        s_Data.CopyCmd = nullptr;
    }

    bool Renderer::IsCopying() { return s_Data.CopyCmd && s_Data.CopyPass; }

    SDL_GPUCopyPass* Renderer::GetCopyPass() { return s_Data.CopyPass; }

    void Renderer::SetContext(const Shared<Window>& window)
    {
        if (window)
            s_Data.RendererContext = window->GetRendererContext();
        else
            s_Data.RendererContext = nullptr;
    }

    RendererContext* Renderer::GetContext() { return s_Data.RendererContext; }
} // namespace Yuzu
