module;
#include <tracy/TracyC.h>

module Yuzu.Core;

namespace Yuzu {
    ProfileZone::ProfileZone(std::string_view name, const std::source_location& loc)
    {
        const char* file = loc.file_name();
        const char* func = loc.function_name();
        std::uint64_t srcloc =
                ___tracy_alloc_srcloc_name(loc.line(), file, std::strlen(file), func, std::strlen(func), name.data(), name.size(), 0);

        TracyCZoneCtx ctx = ___tracy_emit_zone_begin_alloc(srcloc, 1);
        m_ID = ctx.id;
        m_Active = ctx.active;
    }

    ProfileZone::~ProfileZone() { ___tracy_emit_zone_end(TracyCZoneCtx{m_ID, m_Active}); }
} // namespace Yuzu
