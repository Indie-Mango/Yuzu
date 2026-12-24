export module Yuzu.Core:Debug.Check;
import :Debug.Program;
import :IO.Logger;

import std;

export namespace Yuzu {
    [[noreturn]] void AssertFail(std::string_view msg, const std::source_location& loc=std::source_location::current())
    {
        Logger::Error(loc, "Assertion failed: {}", msg);
        Program::Exit();
    }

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
