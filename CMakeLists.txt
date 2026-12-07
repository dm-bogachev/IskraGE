cmake_minimum_required(VERSION 3.24)

project(IskraGE
    VERSION 0.0.1
    DESCRIPTION "Iskra Game Engine"
    LANGUAGES CXX
)

# Support only 64-bit platforms (see PROJECT.md, section 3).
if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "IskraGE supports only 64-bit builds.")
endif()

# Standard C++: 20 supported by the actual GCC/Clang/MSVC.
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Custom CMake modules are located in the cmake/ directory.
list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")

include(Dependencies)

add_executable(iskra
    src/main.cpp
    src/app/Application.cpp
    src/core/Log.cpp
    src/input/Input.hpp
    src/input/Mouse.cpp
    src/input/Keyboard.cpp
    src/input/Key.hpp
    src/renderer/VolkImpl.cpp
    src/renderer/VulkanInstance.cpp
    src/renderer/VulkanInstance.hpp
    src/platform/SDLVulkan.cpp
    src/platform/SDLVulkan.hpp
    src/platform/VulkanLibrary.cpp
    src/platform/VulkanLibrary.hpp
)

target_include_directories(iskra PRIVATE src)
target_link_libraries(iskra PRIVATE SDL3::SDL3)
target_link_libraries(iskra PRIVATE Vulkan::Headers volk::volk_headers)

# Compiler warnings: catch errors at an early stage.
if(MSVC)
    target_compile_options(iskra PRIVATE /W4 /w45038)
else()
    target_compile_options(iskra PRIVATE -Wall -Wextra -Wpedantic)
endif()