cmake_minimum_required(VERSION 3.10)
project(gameboy)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
find_package(glfw3 CONFIG REQUIRED)
add_executable(gameboy
    src/test.cpp
    src/glad.c
)
target_include_directories(gameboy PUBLIC include)
target_link_libraries(gameboy PRIVATE glfw)

