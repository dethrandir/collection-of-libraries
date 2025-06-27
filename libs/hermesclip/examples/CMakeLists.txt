cmake_minimum_required(VERSION 3.10)
project(HermesClipExamples LANGUAGES CXX)

add_executable(basic_example basic_example.cpp)
target_link_libraries(basic_example HermesClip)
target_include_directories(basic_example PRIVATE ${CMAKE_SOURCE_DIR}/include)