module;
#include <tracy/TracyC.h>

module Yuzu.Core;

namespace Yuzu {
    ProfileZone::ProfileZone(std::string_view name, const std::source_location& loc)
    {
#if YUZU_PROFILER_ENABLED
        const char* file = loc.file_name();
        const char* func = loc.function_name();
        std::uint64_t srcloc =
                ___tracy_alloc_srcloc_name(loc.line(), file, std::strlen(file), func, std::strlen(func), name.data(), name.size(), 0);

        auto [id, active] = ___tracy_emit_zone_begin_alloc(srcloc, 1);
        m_ID = id;
        m_Active = active;
#endif
    }

    ProfileZone::~ProfileZone()
    {
#if YUZU_PROFILER_ENABLED
        ___tracy_emit_zone_end(TracyCZoneCtx{.id = m_ID, .active = m_Active});
#endif
    }
} // namespace Yuzu
