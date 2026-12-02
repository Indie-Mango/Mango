add_requires("tracy")

add_requires("vulkan-hpp")
add_requires("vulkan-loader")
add_requires("vk-bootstrap")
add_requires("shaderc")

add_requires("glfw")

add_requires("glm")

add_requires("stb")
add_requires("fastgltf")

add_requires("imgui v1.92.9-docking", {
    configs = {
        glfw = true,
        vulkan = true
    }
})

add_requires("entt")

target("Mango-Driver")
    set_kind("static")
    add_files("Driver/Vulkan/**.cpp")
    add_headerfiles("Driver/Vulkan/**.hpp", {install = false})
    add_includedirs(".", {public = true})

    add_packages("tracy", {public = true})
    add_packages("vulkan-hpp", "vulkan-loader", "vk-bootstrap", "shaderc", {public = true})
    add_defines("VULKAN_HPP_NO_EXCEPTIONS", {public = true})
    add_defines("GLFW_INCLUDE_VULKAN", {public = true})
    add_packages("glfw", {public = true})
    add_packages("glm", {public = true})
    add_packages("stb", {public = true})
    add_packages("fastgltf", {public = true})
    add_packages("imgui", {public = true})
    add_packages("entt", {public = true})

    if is_mode("debug") then
        add_defines("MANGO_DEBUG", {public = true})
    end

    add_defines("MANGO_USE_VULKAN=1", {public = true})

    add_defines("MANGO_TRACY_ENABLED=1", {public = true})

target("Mango-Engine")
    set_kind("static")
    add_files("Mango/**.cpp")
    add_headerfiles("Mango/**.hpp", {install = false})
    add_includedirs(".", {public = true})

    add_deps("Mango-Driver")
