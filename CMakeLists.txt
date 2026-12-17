cmake_minimum_required(VERSION 3.16)
project(mathlib VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)

add_library(mathlib
    src/calculator.cpp
)

target_include_directories(mathlib
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(mathlib
    PUBLIC
        Threads::Threads
)

target_compile_definitions(mathlib
    PUBLIC
        MATHLIB_THREAD_SAFE=1
)

enable_testing()

add_executable(test_calculator
    tests/test_calculator.cpp
)

target_link_libraries(test_calculator
    PRIVATE
        mathlib
)

add_test(NAME calculator_tests COMMAND test_calculator)