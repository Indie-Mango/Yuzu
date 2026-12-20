export module Yuzu.Core:Debug.Profiler;
import :Common;

import std;

export namespace Yuzu {
    class ProfileZone
    {
    public:
        explicit ProfileZone(std::string_view name = {}, const std::source_location& loc = std::source_location::current());
        ~ProfileZone();

        ProfileZone(const ProfileZone& other) = delete;
        ProfileZone& operator=(const ProfileZone& other) = delete;

        ProfileZone(ProfileZone&& other) = delete;
        ProfileZone& operator=(ProfileZone&& other) = delete;

    private:
        U32 m_ID = 0;
        S32 m_Active = 0;
    };
} // namespace Yuzu
