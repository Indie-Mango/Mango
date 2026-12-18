set_languages("c++23")

if is_plat("windows") then
    if is_mode("debug") then
        set_runtimes("MDd")
        add_cxxflags("/arch:AVX2")
    else
        set_runtimes("MD")
        add_cxxflags("-march=native")
    end
end

set_policy("build.c++.modules", true)
set_policy("build.c++.modules.std", true)

add_requires(
        "tracy",
        "vulkan-hpp",
        "vulkan-loader",
        "vk-bootstrap",
        "shaderc",
        "glfw",
        "glm",
        "stb",
        "fastgltf",
        "entt",
        "xsimd"
)

add_requires("imgui v1.92.9-docking", {
    configs = {
        glfw = true,
        vulkan = true
    }
})

target("Mango-Engine")
set_kind("static")

add_files("Mango/**.cpp")
add_files("Mango/**.cppm", { public = true })
add_headerfiles("Mango/**.hpp", { install = false })

add_files("Driver/Vulkan/**.cpp")
add_files("Driver/Vulkan/**.cppm", { public = true })
add_headerfiles("Driver/Vulkan/**.hpp", { install = false })

add_includedirs(".", { public = true })

add_packages(
        "tracy",
        "vulkan-hpp",
        "vulkan-loader",
        "vk-bootstrap",
        "shaderc",
        "glfw",
        "glm",
        "stb",
        "fastgltf",
        "imgui",
        "entt",
        "xsimd",
        { public = true }
)

add_defines(
        "VULKAN_HPP_NO_EXCEPTIONS",
        "GLFW_INCLUDE_VULKAN",
        "GLM_ENABLE_EXPERIMENTAL",
        "MANGO_USE_VULKAN=1",
        "MANGO_TRACY_ENABLED=1",
        { public = true }
)

if is_mode("debug") then
    add_defines("MANGO_DEBUG", { public = true })
end
target_end()

target("Mango-Editor")
set_kind("binary")

add_files("Editor/**.cpp")
add_files("Editor/**.cppm", { public = true })
add_headerfiles("Editor/**.hpp", { install = false })

add_deps("Mango-Engine", { public = true })
target_end()

target("Mango-Tests")
set_kind("binary")

add_files("Tests/**.cpp")
add_files("Tests/**.cppm", { public = true })
add_headerfiles("Tests/**.hpp", { install = false })

add_deps("Mango-Engine", { public = true })
target_end()