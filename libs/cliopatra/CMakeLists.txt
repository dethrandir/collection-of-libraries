cmake_minimum_required(VERSION 3.10)
project(cliopatra)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_library(cliopatra INTERFACE)
target_include_directories(cliopatra INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
add_executable(cliopatra_example examples/basic_example.cpp)
target_link_libraries(cliopatra_example PRIVATE cliopatra)
