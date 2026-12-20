add_requires(
        "tracy",
        "stb"
)

target("Yuzu")
set_kind("static")

add_files("Yuzu/**.cpp")
add_files("Yuzu/**.cppm", { public = true })
add_headerfiles("Yuzu/**.hpp", { install = false })

add_includedirs(".", { public = true })

add_packages(
        "tracy",
        "stb",
        { public = true }
)

add_defines(
        "YUZU_PROFILER_ENABLED=1",
        { public = true }
)

target_end()