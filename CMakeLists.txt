cmake_minimum_required(VERSION 3.16)
project(sync_primitives C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_subdirectory(lib)
add_subdirectory(example)

enable_testing()
add_subdirectory(test)
