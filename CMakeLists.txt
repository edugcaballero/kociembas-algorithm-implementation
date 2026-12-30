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
# Core Library
# =================================

add_library(kociemba_core
    src/FaceletCube.cpp
)

target_include_directories(kociemba_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)


# =================================
# Main Executable
# =================================

add_executable(kociemba
    app/main.cpp
)

target_link_libraries(kociemba
    PRIVATE
        kociemba_core
)


# =================================
# Testing
# =================================

include(CTest)

if(BUILD_TESTING)
    add_executable(facelet_cube_tests
        tests/FaceletCubeTests.cpp
    )

    target_link_libraries(facelet_cube_tests
        PRIVATE
            kociemba_core
    )

    add_test(
        NAME FaceletCubeTests
        COMMAND facelet_cube_tests
    )
endif()


# =================================
# Compiler Warnings
# =================================

if(MSVC)
    target_compile_options(kociemba_core PRIVATE /W4)
    target_compile_options(kociemba PRIVATE /W4)

    if(BUILD_TESTING)
        target_compile_options(facelet_cube_tests PRIVATE /W4)
    endif()
else()
    target_compile_options(kociemba_core PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )

    target_compile_options(kociemba PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )

    if(BUILD_TESTING)
        target_compile_options(facelet_cube_tests PRIVATE
            -Wall
            -Wextra
            -Wpedantic
        )
    endif()
endif()