export module Yuzu.Core:Debug.Program;
import :Common;

import std;

export namespace Yuzu::Program {
    [[noreturn]] void Exit() { std::abort(); }

    namespace ExitCode {
        constexpr S32 Success = 0;
        constexpr S32 Fail = -1;
    } // namespace ExitCode
} // namespace Yuzu::Program
