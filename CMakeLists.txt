
cmake_minimum_required(VERSION 3.28)
project(OneMoreTIme LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(BUILD_SHARED_LIBS OFF)

if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    set(USE_MSVC_RUNTIME_LIBRARY_DLL OFF)
elseif(MINGW)
    add_link_options(-static)
endif()

include(FetchContent)

set(GLFW_BUILD_DOCS OFF)
set(GLFW_BUILD_TESTS OFF)
set(GLFW_BUILD_EXAMPLES OFF)
set(GLFW_INSTALL OFF)

FetchContent_Declare(glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG 3.4
        GIT_SHALLOW TRUE
        EXCLUDE_FROM_ALL
        SYSTEM
)

FetchContent_MakeAvailable(glfw)

FetchContent_Declare(glad
        GIT_REPOSITORY https://github.com/Dav1dde/glad.git
        GIT_TAG v2.0.8
        GIT_SHALLOW TRUE
        SOURCE_SUBDIR cmake
        EXCLUDE_FROM_ALL
        SYSTEM
)

FetchContent_MakeAvailable(glad)
glad_add_library(glad_gl STATIC API gl:core=3.3)

# Treat generated GLAD headers as system headers
set_target_properties(glad_gl PROPERTIES
        INTERFACE_SYSTEM_INCLUDE_DIRECTORIES
        "${CMAKE_BINARY_DIR}/gladsources/glad_gl/include"
)

find_package(OpenGL REQUIRED)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
        src/*.cc
        src/*.cpp
)

add_executable(OneMoreTIme ${SOURCES})

target_compile_definitions(OneMoreTIme PRIVATE
        ASSET_DIR="${CMAKE_SOURCE_DIR}/assets/"
        SHADER_DIR="${CMAKE_SOURCE_DIR}/src/shaders/"
)

target_link_libraries(OneMoreTIme PRIVATE
        glfw
        glad_gl
        OpenGL::GL
)
