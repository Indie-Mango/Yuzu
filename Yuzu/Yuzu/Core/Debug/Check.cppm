export module Yuzu.Core:Debug.Check;
import :Debug.Program;
import :IO.Logger;

import std;

namespace Yuzu {
    namespace {
        void AssertFail(std::string_view msg, const std::source_location& loc)
        {
            Logger::Error(loc, "Assertion failed: {}", msg);
            Program::Exit();
        }
    } // namespace
} // namespace Yuzu

export namespace Yuzu {
    template<std::invocable F>
    void ContractAssert(F&& cond, std::string_view msg = "", const std::source_location& loc = std::source_location::current())
    {
#if YUZU_ENABLE_CONTRACTS
        if (!std::invoke(cond)) [[unlikely]]
        {
            AssertFail(msg, loc);
        }
#endif
    }

    template<std::invocable F>
    void Assert(F&& cond, std::string_view msg = "", const std::source_location& loc = std::source_location::current())
    {
        if (!std::invoke(cond)) [[unlikely]]
        {
            AssertFail(msg, loc);
        }
    }
} // namespace Yuzu
