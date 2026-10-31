cmake_minimum_required(VERSION 3.5)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

project(tntu_tui)
add_executable(tntu_tui
    ${CMAKE_SOURCE_DIR}/tui/src/main.cpp
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_subdirectory(libtntu)

target_include_directories(tntu_tui
    PRIVATE
        ${CMAKE_SOURCE_DIR}/libtntu/include
)
target_link_libraries(tntu_tui 
    PRIVATE
        libtntu
)
