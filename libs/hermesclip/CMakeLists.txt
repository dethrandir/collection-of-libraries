cmake_minimum_required(VERSION 3.10)
project(HermesClip LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Kütüphane kaynakları
add_library(HermesClip
    src/HermesClip.cpp
    include/HermesClip.hpp
)

target_include_directories(HermesClip PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Örnekler
add_executable(basic_example examples/basic_example.cpp)
target_link_libraries(basic_example HermesClip)
target_include_directories(basic_example PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Platforma özel kütüphaneler
target_link_libraries(HermesClip
    PRIVATE
    $<$<PLATFORM_ID:Linux>:pthread>
    $<$<PLATFORM_ID:Windows>:user32>
    $<$<PLATFORM_ID:Darwin>:-framework Cocoa>
)

# Kurulum hedefi (opsiyonel)
install(TARGETS HermesClip
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)
install(DIRECTORY include/ DESTINATION include)
