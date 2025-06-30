cmake_minimum_required(VERSION 3.10)
project(Localita LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_library(localita
    src/FileUtils.cpp
    src/StringUtils.cpp
    src/Localita.cpp
)

target_include_directories(localita PUBLIC ${PROJECT_SOURCE_DIR}/include)
