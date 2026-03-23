cmake_minimum_required(VERSION 3.10)
project(gameboy)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
find_package(glfw3 CONFIG REQUIRED)
#add_executable(gameboy
#    src/main.cpp
#    src/glad.c
#    src/cartridge.cpp
#    src/cpu.cpp
#)
file(GLOB SOURCES 
  "src/*.cpp" 
  "src/*.c" "src/*.cc" 
  "src/cpu/*.cpp"
  "src/graphics/*.cpp"
)
add_executable(gameboy
  ${SOURCES}
  src/glad.c
)
# build flags
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS}")
target_include_directories(gameboy PUBLIC 
  include 
  include/cpu
  include/graphics
)
target_link_libraries(gameboy PRIVATE glfw)

