cmake_minimum_required(VERSION 3.10)
project(SignalVisualizer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(SignalVisualizer src/main.cpp)

if(MSVC)
    target_compile_options(SignalVisualizer PRIVATE /W4)
else()
    target_compile_options(SignalVisualizer PRIVATE -Wall -Wextra -Wpedantic)
endif()
