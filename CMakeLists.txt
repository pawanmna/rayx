cmake_minimum_required(VERSION 3.20)

project(raytracer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

find_package(OpenMP REQUIRED)

add_executable(raytracer
  src/main.cc
)
target_compile_options(raytracer PRIVATE -O3 -march=native -fopenmp)
target_link_libraries(raytracer PRIVATE OpenMP::OpenMP_CXX)
target_include_directories(raytracer PRIVATE include)
