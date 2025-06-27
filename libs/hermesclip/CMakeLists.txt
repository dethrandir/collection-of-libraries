cmake_minimum_required(VERSION 3.10)
project(HermesClip LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(HermesClip
    src/HermesClip.cpp
    include/HermesClip.hpp
)

target_include_directories(HermesClip PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(HermesClip
    PRIVATE
    $<$<PLATFORM_ID:Linux>:pthread>
    $<$<PLATFORM_ID:Windows>:user32>
    $<$<PLATFORM_ID:Darwin>:-framework Cocoa>
)

install(TARGETS HermesClip
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)
install(DIRECTORY include/ DESTINATION include)

option(BUILD_EXAMPLES "Build examples" ON)
if(BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()