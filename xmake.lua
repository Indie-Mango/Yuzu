set_project("Yuzu")
add_rules("mode.debug", "mode.release")
add_rules("plugin.compile_commands.autoupdate")

set_languages("c++23")

set_policy("build.c++.modules", true)
set_policy("build.c++.modules.std", true)

if is_plat("windows") then
    if is_mode("debug") then
        set_runtimes("MDd")
        add_cxxflags("/arch:AVX2")
    else
        set_runtimes("MD")
        add_cxxflags("-march=native")
    end
end

if is_mode("debug") then
    set_optimize("none")
elseif is_mode("release") then
    set_optimize("fastest")
    set_strip("all")
end

includes("Yuzu")
includes("Sandbox")
