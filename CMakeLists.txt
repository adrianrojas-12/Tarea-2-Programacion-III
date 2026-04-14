cmake_minimum_required(VERSION 4.0)
project(Tarea_2)

set(CMAKE_CXX_STANDARD 20)

add_executable(Tarea_2 main.cpp
        test_sum.cpp
        test_mean.cpp
        test_variance.cpp
        test_max.cpp
        test_variadic.cpp)
