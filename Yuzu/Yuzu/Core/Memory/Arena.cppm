export module Yuzu.Core:Memory.Arena;
import :Common;
import :Memory.Smart;
import :Debug.Check;

import std;

export namespace Yuzu {
    class Arena
    {
    public:
        Arena(USize size) : m_Memory{new std::byte[size]}, m_Size{size} {}

        ~Arena()
        {
            Reset();

            delete m_Memory;
        }

        Arena(const Arena& other) = delete;
        Arena& operator=(const Arena& other) = delete;

        Arena(Arena&& other) = delete;
        Arena& operator=(Arena&& other) = delete;

        template<typename T, typename... Args>
        [[nodiscard]] T* Create(Args&&... args)
        {
            void* ptr = m_Memory + m_Offset;
            USize space = m_Size - m_Offset;

            if (std::align(alignof(T), sizeof(T), ptr, space) == nullptr) [[unlikely]]
                OutOfMemory();

            T* obj = std::construct_at(static_cast<T*>(ptr), std::forward<Args>(args)...);

            m_Offset = m_Size - space + sizeof(T);
            return obj;
        }

        template<typename T>
        void Destroy(T* obj)
        {
            std::destroy_at<T>(obj);
        }

        void Reset() { m_Offset = 0; }

        USize Size() const { return m_Size; }
        USize Space() const { return m_Size - m_Offset; }

    private:
        [[noreturn]] static void OutOfMemory()
        {
            Logger::Error("Arena out of memory");
            Program::Exit();
        }

    private:
        std::byte* m_Memory;
        USize m_Size;
        USize m_Offset = 0;
    };
} // namespace Yuzu
