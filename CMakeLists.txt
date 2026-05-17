cmake_minimum_required(VERSION 3.10)
project(MiniGameCollection VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Compiler warnings
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -O2)
endif()

# Source files
set(SOURCES
    main.cpp
    src/menu.cpp
    src/tictactoe.cpp
    src/snake.cpp
)

add_executable(MiniGames ${SOURCES})

target_include_directories(MiniGames PRIVATE include)

# On Windows with MSVC, disable the secure CRT warnings
if(MSVC)
    target_compile_definitions(MiniGames PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()
