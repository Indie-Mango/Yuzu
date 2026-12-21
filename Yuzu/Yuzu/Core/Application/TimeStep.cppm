export module Yuzu.Core:Application.TimeStep;
import :Common;

export namespace Yuzu {
    struct TimeStep
    {
        F32 Time = 0.0f;

        TimeStep() { m_LastTime = std::chrono::steady_clock::now(); }

        void Update()
        {
            auto current = std::chrono::steady_clock::now();
            Time = std::chrono::duration<F32>(current - m_LastTime).count();
            m_LastTime = current;
        }

    private:
        std::chrono::time_point<std::chrono::steady_clock> m_LastTime;
    };
} // namespace Yuzu
