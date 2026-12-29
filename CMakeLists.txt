cmake_minimum_required(VERSION 3.20)

project(Project-001
        VERSION 1.0
        LANGUAGES C CXX
)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(Project-001
    src/main.cpp
    src/parser.cpp
    src/Built_in.cpp
    src/echo.cpp
)

target_include_directories(Project-001
    PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

target_compile_options(Project-001 PRIVATE
    $<$<COMPILE_LANGUAGE:C>: -Wall;-Wextra;-Wpedantic>
    $<$<COMPILE_LANGUAGE:CXX>: -Wall;-Wextra;-Wpedantic;-g;-O0>
)
