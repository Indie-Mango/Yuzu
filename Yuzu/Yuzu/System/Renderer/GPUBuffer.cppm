module;
#include <SDL3/SDL.h>

export module Yuzu.System.Renderer:GPUBuffer;
import Yuzu.Core;

export namespace Yuzu {
    namespace Renderer {
        SDL_GPURenderPass* AcquirePass();
    }

    class GPUBuffer
    {
    public:
        GPUBuffer(SDL_GPUBufferUsageFlags usage, const void* data, U32 size);
        ~GPUBuffer();

        GPUBuffer(const GPUBuffer&) = delete;
        GPUBuffer& operator=(const GPUBuffer&) = delete;

        GPUBuffer(GPUBuffer&& other) noexcept : m_Buffer(std::exchange(other.m_Buffer, nullptr)) {}

        GPUBuffer& operator=(GPUBuffer&& other) noexcept
        {
            std::swap(m_Buffer, other.m_Buffer);
            return *this;
        }

        SDL_GPUBuffer* Handle() const { return m_Buffer; }

    private:
        void Upload(SDL_GPUCopyPass* copy, const void* data, U32 size) const;

    private:
        SDL_GPUBuffer* m_Buffer;
    };

    template<class Vertex>
        requires(std::is_trivially_copyable_v<Vertex>)
    class VertexBuffer
    {
    public:
        VertexBuffer(std::span<const Vertex> v) :
            m_Buffer(SDL_GPU_BUFFERUSAGE_VERTEX, v.data(), static_cast<U32>(v.size_bytes())), m_Count(static_cast<U32>(v.size()))
        {
        }

        ~VertexBuffer() = default;

        VertexBuffer(const VertexBuffer& other) = delete;
        VertexBuffer& operator=(const VertexBuffer& other) = delete;

        VertexBuffer(VertexBuffer&& other) noexcept :
            m_Buffer(std::exchange(other.m_Buffer, nullptr)), m_Count(std::exchange(other.Count(), 0))
        {
        }

        VertexBuffer& operator=(VertexBuffer&& other) noexcept
        {
            std::swap(m_Buffer, other.m_Buffer);
            std::swap(m_Count, other.m_Count);
            return *this;
        }

        void Bind(U32 slot) const
        {
            SDL_GPUBufferBinding b{};
            b.buffer = m_Buffer.Handle();
            SDL_BindGPUVertexBuffers(Renderer::AcquirePass(), slot, &b, 1);
        }

        U32 Count() const { return m_Count; }

    private:
        GPUBuffer m_Buffer;
        U32 m_Count = 0;
    };

    class IndexBuffer
    {
    public:
        IndexBuffer(std::span<const U32> i) :
            m_Buffer(SDL_GPU_BUFFERUSAGE_INDEX, i.data(), static_cast<U32>(i.size_bytes())), m_Count(static_cast<U32>(i.size()))
        {
        }

        void Bind() const
        {
            SDL_GPUBufferBinding b{};
            b.buffer = m_Buffer.Handle();
            SDL_BindGPUIndexBuffer(Renderer::AcquirePass(), &b, SDL_GPU_INDEXELEMENTSIZE_32BIT);
        }

        U32 Count() const { return m_Count; }

    private:
        GPUBuffer m_Buffer;
        U32 m_Count;
    };
} // namespace Yuzu
