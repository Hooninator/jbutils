cmake_minimum_required(VERSION 3.30)
project(jbutils LANGUAGES C CXX CUDA)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_FLAGS "-O3")

include_directories(include)
add_subdirectory(test)
