cmake_minimum_required(VERSION 3.16)

project(kociemba_cpp
        VERSION 0.1.0
        LANGUAGES CXX
)

# =================================
# C++ Standard
# =================================

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


# =================================
# Main Executable
# =================================

add_executable(kociemba
        app/main.cpp
)


# =================================
# Compiler Warnings
# =================================

if(MSVC)
    target_compile_options(kociemba PRIVATE /W4)
else()
    target_compile_options(kociemba PRIVATE
            -Wall
            -Wextra
            -Wpedantic
    )
endif()