cmake_minimum_required(VERSION 3.10)
project(Cliopatra)

set(CMAKE_CXX_STANDARD 17)

include_directories(include)

add_executable(cliopatra src/Cliopatra.cpp)
add_executable(basic_example examples/basic_example.cpp src/Cliopatra.cpp)
