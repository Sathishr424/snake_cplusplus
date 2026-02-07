cmake_minimum_required(VERSION 3.21)
project(snake LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL3 CONFIG REQUIRED)
add_executable(snake main.cpp src/App.cpp)
target_link_libraries(snake PRIVATE SDL3::SDL3)
