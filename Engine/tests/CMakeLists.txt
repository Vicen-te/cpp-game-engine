# Tests of the engine core that need no window, GPU or third-party library:
#   cmake -S Engine/tests -B build/tests
#   cmake --build build/tests --config Debug
#   ctest --test-dir build/tests -C Debug --output-on-failure
cmake_minimum_required(VERSION 3.20)
project(engine_tests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(kernel_test kernel_test.cpp ../code/sources/Kernel.cpp)
if (MSVC)
    target_compile_options(kernel_test PRIVATE /permissive- /W4)
else()
    target_compile_options(kernel_test PRIVATE -Wall -Wextra)
endif()

enable_testing()
add_test(NAME kernel COMMAND kernel_test)
