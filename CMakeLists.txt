cmake_minimum_required(VERSION 4.5)
project(OneMoreTIme)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
set(BUILD_SHARED_LIBS OFF)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 6.0
        GIT_SHALLOW TRUE)

FetchContent_Declare(raylib_cpp
        GIT_REPOSITORY https://github.com/RobLoach/raylib-cpp.git
        GIT_TAG v6.0.3
        GIT_SHALLOW TRUE)

FetchContent_MakeAvailable(raylib raylib_cpp)

if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
elseif(MINGW)
    add_link_options(-static)
endif()

set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

add_executable(OneMoreTIme src/main.cpp)
target_link_libraries(OneMoreTIme PRIVATE raylib raylib_cpp)