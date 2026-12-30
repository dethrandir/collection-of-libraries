cmake_minimum_required(VERSION 3.10)

# Project name and version
project(minifetcher VERSION 1.0)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Include directories
include_directories(include)

# Source files
set(SOURCES
    src/main.cpp
    src/FetchUtils.cpp
    src/CommandUtils.cpp
    src/FileUtils.cpp
    src/ConfigUtils.cpp
)

# Add executable
add_executable(minifetcher ${SOURCES})

# Link libraries if needed (e.g., pthread)
target_link_libraries(minifetcher pthread)