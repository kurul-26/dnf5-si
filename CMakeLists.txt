cmake_minimum_required(VERSION 3.21)
project(dnf5-si VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(dnf5-si SHARED src/dnf5_si_intercept.cpp)
target_link_libraries(dnf5-si PRIVATE dl)
