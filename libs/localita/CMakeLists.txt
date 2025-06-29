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


add_executable(test_fileutils tests/test_fileutils.cpp)
target_link_libraries(test_fileutils localita)


enable_testing()
add_test(NAME RunFileUtilsTest COMMAND test_fileutils)
