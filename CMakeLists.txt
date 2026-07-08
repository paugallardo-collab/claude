cmake_minimum_required(VERSION 3.16)
project(SnakeGame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(snake
    src/main.cpp
    src/game.cpp
    src/snake.cpp
    src/food.cpp
    src/platform.cpp
)

target_include_directories(snake PRIVATE src)

if (MSVC)
    target_compile_options(snake PRIVATE /W4 /permissive-)
else()
    target_compile_options(snake PRIVATE -Wall -Wextra -Wpedantic)
endif()
