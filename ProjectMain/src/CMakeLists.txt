cmake_minimum_required(VERSION 3.8)
project(pdeSolver VERSION 0.3.0 LANGUAGES CXX)
add_executable(output main.cpp Grid.cpp Boundary.cpp Solver.cpp)
target_compile_features(output PUBLIC cxx_std_17)