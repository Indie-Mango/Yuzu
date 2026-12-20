export module Yuzu.Core:IO.Logger;
import std;
import <source_location>;

export namespace Yuzu {
    class Logger
    {
    private:
        template<typename... Args>
        struct FormatWithLocation
        {
            std::format_string<Args...> Fmt;
            std::source_location Loc;

            template<typename T>
                requires std::convertible_to<const T&, std::string_view>
            consteval FormatWithLocation(const T& fmt, std::source_location loc = std::source_location::current()) : Fmt{fmt}, Loc{loc}
            {
            }
        };

        template<typename... Args>
        using Format = FormatWithLocation<std::type_identity_t<Args>...>;

    public:
        template<typename... Args>
        static void Error(Format<Args...> fmt, Args&&... args)
        {
            std::cout << s_RedColor << "[ERROR] from " << fmt.Loc.file_name() << " on line " << fmt.Loc.line() << '\n';
            std::cout << std::format(fmt.Fmt, std::forward<Args>(args)...) << '\n' << s_StandardColor;
            std::cout.flush();
        }

        template<typename... Args>
        static void Warning(Format<Args...> fmt, Args&&... args)
        {
            std::cout << s_YellowColor << "[WARNING] from " << fmt.Loc.file_name() << " on line " << fmt.Loc.line() << '\n';
            std::cout << std::format(fmt.Fmt, std::forward<Args>(args)...) << '\n' << s_StandardColor;
            std::cout.flush();
        }

        template<typename... Args>
        static void Info(Format<Args...> fmt, Args&&... args)
        {
            std::cout << s_BlueColor << "[INFO] from " << fmt.Loc.file_name() << " on line " << fmt.Loc.line() << '\n';
            std::cout << std::format(fmt.Fmt, std::forward<Args>(args)...) << '\n' << s_StandardColor;
            std::cout.flush();
        }

    private:
        static constexpr auto s_RedColor = "\033[31m";
        static constexpr auto s_YellowColor = "\033[33m";
        static constexpr auto s_BlueColor = "\033[34m";
        static constexpr auto s_StandardColor = "\033[0m";
    };
} // namespace Yuzu
