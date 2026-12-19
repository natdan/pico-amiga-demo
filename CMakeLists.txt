cmake_minimum_required(VERSION 3.12)
include(pico_sdk_import.cmake)

project(pico_amiga_demo C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
pico_sdk_init()

add_compile_options(-Wall)

add_subdirectory(pico_amiga_demo)
