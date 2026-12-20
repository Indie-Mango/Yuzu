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
            consteval FormatWithLocation(const T& fmt, const std::source_location& loc = std::source_location::current()) :
                Fmt{fmt}, Loc{loc}
            {
            }
        };

        template<typename... Args>
        using Format = FormatWithLocation<std::type_identity_t<Args>...>;

    public:
        template<typename... Args>
        static void Error(Format<Args...> fmt, Args&&... args)
        {
            Write(s_RedColor, "ERROR", fmt.Loc, std::format(fmt.Fmt, std::forward<Args>(args)...));
        }

        template<typename... Args>
        static void Error(const std::source_location& loc, std::format_string<Args...> fmt, Args&&... args)
        {
            Write(s_RedColor, "ERROR", loc, std::format(fmt, std::forward<Args>(args)...));
        }

        template<typename... Args>
        static void Warning(Format<Args...> fmt, Args&&... args)
        {
            Write(s_YellowColor, "WARNING", fmt.Loc, std::format(fmt.Fmt, std::forward<Args>(args)...));
        }

        template<typename... Args>
        static void Warning(const std::source_location& loc, std::format_string<Args...> fmt, Args&&... args)
        {
            Write(s_YellowColor, "WARNING", loc, std::format(fmt, std::forward<Args>(args)...));
        }

        template<typename... Args>
        static void Info(Format<Args...> fmt, Args&&... args)
        {
            Write(s_BlueColor, "INFO", fmt.Loc, std::format(fmt.Fmt, std::forward<Args>(args)...));
        }

        template<typename... Args>
        static void Info(const std::source_location& loc, std::format_string<Args...> fmt, Args&&... args)
        {
            Write(s_BlueColor, "INFO", loc, std::format(fmt, std::forward<Args>(args)...));
        }

    private:
        static void Write(std::string_view color, std::string_view level, const std::source_location& loc, std::string_view message)
        {
            std::cout << color << '[' << level << "] from " << loc.file_name() << " on line " << loc.line() << '\n'
                      << message << '\n'
                      << s_StandardColor;
            std::cout.flush();
        }

    private:
        static constexpr auto s_RedColor = "\033[31m";
        static constexpr auto s_YellowColor = "\033[33m";
        static constexpr auto s_BlueColor = "\033[34m";
        static constexpr auto s_StandardColor = "\033[0m";
    };
} // namespace Yuzu
