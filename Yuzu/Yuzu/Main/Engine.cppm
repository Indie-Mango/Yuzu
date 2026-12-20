export module Yuzu.Main:Engine;
import :Application;

import std;

export namespace Yuzu {
    class Engine
    {
    public:
        Engine(const Engine& other) = delete;
        Engine& operator=(const Engine& other) = delete;

        Engine(Engine&& other) = delete;
        Engine& operator=(Engine&& other) = delete;

        static Engine* Init(std::vector<std::string>&& args, Arena& arena,
                            const std::function<Application*(std::vector<std::string>&&)>& createApplication);
        static void Shutdown();

        void MainLoop(Arena& frameArena) const;

    private:
        Engine(std::vector<std::string>&& args,Arena& arena, const std::function<Application*(std::vector<std::string>&&)>& createApplication);
        ~Engine();

    private:
        inline static Engine* s_Engine = nullptr;
        inline static F32 s_FixedTimeStep = 1.0f / 60.0f;

        Application* m_Application;
        Arena& m_Arena;
    };
} // namespace Yuzu
