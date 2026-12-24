module Yuzu.Main;
import Yuzu.Core;

import Yuzu.System.Renderer;

namespace Yuzu {
    Engine* Engine::Init(std::vector<std::string>&& args, Arena& arena,
                         const std::function<Application*(std::vector<std::string>&&)>& createApplication)
    {
        ContractAssert([&]() { return s_Engine == nullptr; });

        new Engine{std::move(args), arena, createApplication};

        return s_Engine;
    }

    void Engine::Shutdown()
    {
        ContractAssert([&]() { return s_Engine != nullptr; });
    }

    void Engine::MainLoop(Arena& frameArena)
    {
        TimeStep ts;
        F32 accumulatedTime = 0.0f;

        while (m_Application->IsRunning())
        {
            frameArena.Reset();

            SDLContext::PollEvents(m_EventBus, m_Window);

            ts.Update();
            accumulatedTime += ts.Time;

            m_Application->Update(ts.Time);

            while (accumulatedTime - s_FixedTimeStep >= 0.0f)
            {
                m_Application->FixedUpdate(s_FixedTimeStep);
                accumulatedTime -= s_FixedTimeStep;
            }

            Renderer::BeginFrame();
            if (Renderer::CanRender())
            {
                m_Application->Render();
            }
            Renderer::EndFrame();

            m_EventBus.Flush();
        }
    }

    Engine::Engine(std::vector<std::string>&& args, Arena& arena,
                   const std::function<Application*(std::vector<std::string>&&)>& createApplication) : m_Arena(arena)
    {
        s_Engine = this;

        m_Window = Shared<Window>::Create(WindowCreateInfo{});
        Renderer::SetContext(m_Window);

        m_Application = createApplication(std::move(args));
    }

    Engine::~Engine()
    {
        Renderer::SetContext({});

        m_Window->Close();
        m_Window.Reset();

        delete m_Application;
    }
} // namespace Yuzu
