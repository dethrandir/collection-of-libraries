cmake_minimum_required(VERSION 3.10)
project(BetterOutTest)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

include_directories(include)

add_executable(BetterOutTest test/main.cpp)
