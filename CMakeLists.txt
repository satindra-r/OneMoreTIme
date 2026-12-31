cmake_minimum_required(VERSION 3.28)
project(OneMoreTIme LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

set(BUILD_SHARED_LIBS OFF)
if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    set(SFML_USE_STATIC_STD_LIBS ON)
elseif(MINGW)
    set(SFML_USE_STATIC_STD_LIBS ON)
    add_link_options(-static)
endif()

include(FetchContent)
set(SFML_BUILD_NETWORK OFF)

FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.1.0
        GIT_SHALLOW TRUE
        EXCLUDE_FROM_ALL
        SYSTEM)

FetchContent_MakeAvailable(SFML)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cc  src/*.hh)

add_executable(OneMoreTIme ${SOURCES})
target_compile_definitions(OneMoreTIme PRIVATE ASSET_DIR="${CMAKE_SOURCE_DIR}/assets/")
target_link_libraries(OneMoreTIme PRIVATE SFML::Graphics SFML::Audio)
