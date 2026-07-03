cmake_minimum_required(VERSION 3.20)

project(raytracer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

add_executable(raytracer
  src/main.cc
)
target_compile_options(raytracer PRIVATE -O3 -march=native)

target_include_directories(raytracer PRIVATE include)
