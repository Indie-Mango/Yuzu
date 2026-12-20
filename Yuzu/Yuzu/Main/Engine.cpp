module Yuzu.Main;
import Yuzu.Core;

namespace Yuzu {
    Engine* Engine::Init(std::vector<std::string>&& args, Arena& arena,
                         const std::function<Application*(std::vector<std::string>&&)>& createApplication)
    {
        ContractAssert([&]() { return s_Engine == nullptr; });

        s_Engine = new Engine{std::move(args), arena, createApplication};

        return s_Engine;
    }

    void Engine::Shutdown()
    {
        ContractAssert([&]() { return s_Engine != nullptr; });
    }

    void Engine::MainLoop(Arena& frameArena) const
    {
        TimeStep ts;
        F32 accumulatedTime = 0.0f;

        while (m_Application->IsRunning())
        {
            frameArena.Reset();

            ts.Update();
            accumulatedTime += ts.Time;

            m_Application->Update(ts.Time);

            while (accumulatedTime - s_FixedTimeStep >= 0.0f)
            {
                m_Application->FixedUpdate(s_FixedTimeStep);
                accumulatedTime -= s_FixedTimeStep;
            }
        }
    }

    Engine::Engine(std::vector<std::string>&& args, Arena& arena,
                   const std::function<Application*(std::vector<std::string>&&)>& createApplication) : m_Arena(arena)
    {
        m_Application = createApplication(std::move(args));
    }

    Engine::~Engine() { delete m_Application; }
} // namespace Yuzu
