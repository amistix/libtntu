cmake_minimum_required(VERSION 3.5)
project(tntu_tui)
add_executable(tntu_tui
    ${CMAKE_SOURCE_DIR}/tui/src/main.cpp
    ${CMAKE_SOURCE_DIR}/lib/tntu/src/api.cpp
)

add_subdirectory(third_party/cpr)
target_include_directories(tntu_tui
    PRIVATE
        ${CMAKE_SOURCE_DIR}/third_party/cpr/include
        ${CMAKE_SOURCE_DIR}/lib/tntu/include
)
target_link_libraries(tntu_tui PRIVATE cpr::cpr)
