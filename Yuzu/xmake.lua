add_requires(
        "tracy",
        "libsdl3"
)

target("Yuzu")
set_kind("static")

add_files("Yuzu/**.cpp")
add_files("Yuzu/**.cppm", { public = true })
add_headerfiles("Yuzu/**.hpp", { install = false })

add_includedirs(".", { public = true })

add_packages(
        "tracy",
        "libsdl3",
        { public = true }
)

if is_mode("debug") then
    add_defines("YUZU_PROFILER_ENABLED=1", "YUZU_ENABLE_CONTRACTS=1", { public = true })
    add_defines("YUZU_DEBUG_BUILD=1", {public = true})
elseif is_mode("release") then
    add_defines("YUZU_PROFILER_ENABLED=0", "YUZU_ENABLE_CONTRACTS=0", { public = true })
    add_defines("YUZU_DEBUG_BUILD=0", {public = true})
end

target_end()
