export module Yuzu.Main;
export import :Application;
export import :Engine;

import Yuzu.Core;

export namespace Yuzu {
    class Main
    {
    public:
        static S32 Run(std::vector<std::string>&& args,
                       const std::function<Application*(std::vector<std::string>&&)>& createApplication)
        {
            Arena engineArena{1'000'000};
            Arena frameArena{200'000};

            Engine* e = Engine::Init(std::move(args), engineArena, createApplication);
            e->MainLoop(frameArena);
            Engine::Shutdown();

            return Program::ExitCode::Success;
        }
    };
} // namespace Yuzu
