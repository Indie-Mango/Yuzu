export module Yuzu.Main;
import Yuzu.Core;

export namespace Yuzu {
    class Main
    {
    public:
        static S8 Run(std::vector<std::string>&& args)
        {
            ProfileZone zone{"Main"};

            Arena arena{1'000'000};
            F32* f = arena.Create<F32>(0.567f);
            F64* g = arena.Create<F64>(67.086969);
            F32* h = arena.Create<F32>(883.34);

            bool b = arena.Create<bool>(false);

            return Program::ExitCode::Success;
        }
    };
} // namespace Yuzu
