target("Sandbox")
set_kind("binary")

add_files("./**.cpp")
add_deps("Yuzu")

target_end()
