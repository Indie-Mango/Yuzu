module;
#include <SDL3/SDL.h>

module Yuzu.System.Renderer;

namespace Yuzu {
    GPUBuffer::GPUBuffer(SDL_GPUBufferUsageFlags usage, const void* data, U32 size)
    {
        SDL_GPUBufferCreateInfo info{};
        info.usage = usage;
        info.size = size;
        m_Buffer = SDL_CreateGPUBuffer(Renderer::GetContext()->Device, &info);
        Assert([&]() { return m_Buffer; }, "Failed to create SDL GPU buffer");

        if (Renderer::IsCopying())
            Upload(Renderer::GetCopyPass(), data, size);
        else
            Renderer::Copy([&]() { Upload(Renderer::GetCopyPass(), data, size); });
    }

    GPUBuffer::~GPUBuffer()
    {
        if (m_Buffer)
            SDL_ReleaseGPUBuffer(Renderer::GetContext()->Device, m_Buffer);
    }

    void GPUBuffer::Upload(SDL_GPUCopyPass* copy, const void* data, U32 size) const
    {
        SDL_GPUTransferBufferCreateInfo transferInfo{};
        transferInfo.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
        transferInfo.size = size;
        SDL_GPUTransferBuffer* tb = SDL_CreateGPUTransferBuffer(Renderer::GetContext()->Device, &transferInfo);
        Assert([&]() { return tb; }, "Failed to create SDL GPU buffer");

        void* dst = SDL_MapGPUTransferBuffer(Renderer::GetContext()->Device, tb, false);
        if (!dst)
        {
            SDL_ReleaseGPUTransferBuffer(Renderer::GetContext()->Device, tb);
            AssertFail("Failed to create transfer command buffer");
        }

        memcpy(dst, data, size);
        SDL_UnmapGPUTransferBuffer(Renderer::GetContext()->Device, tb);

        SDL_GPUTransferBufferLocation src{};
        src.transfer_buffer = tb;
        SDL_GPUBufferRegion region{};
        region.buffer = m_Buffer;
        region.size = size;
        SDL_UploadToGPUBuffer(copy, &src, &region, false);

        SDL_ReleaseGPUTransferBuffer(Renderer::GetContext()->Device, tb);
    }
} // namespace Yuzu
