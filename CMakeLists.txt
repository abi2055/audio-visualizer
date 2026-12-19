cmake_minimum_required(VERSION 3.20)
project(AudioVisualizer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(dsp STATIC src/dsp/DspMath.cpp)
target_include_directories(dsp PUBLIC src)
target_compile_options(dsp PRIVATE -Wall -Wextra)

# the test program
add_executable(test_dsp tests/test_dsp.cpp)
target_link_libraries(test_dsp PRIVATE dsp)
