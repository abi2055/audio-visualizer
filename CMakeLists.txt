cmake_minimum_required(VERSION 3.20)
project(AudioVisualizer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(dsp STATIC src/dsp/DspMath.cpp)
target_include_directories(dsp PUBLIC src)
target_compile_options(dsp PRIVATE -Wall -Wextra)
