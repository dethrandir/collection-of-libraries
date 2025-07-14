cmake_minimum_required(VERSION 3.16)
project(Configura LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include headers
include_directories(include)

# Library target
add_library(configura
    src/Configura.cpp
    src/FileUtils.cpp
    src/StringUtils.cpp
)

target_include_directories(configura PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Test executable
add_executable(configura_test
    test/example.cpp
)

target_link_libraries(configura_test configura)