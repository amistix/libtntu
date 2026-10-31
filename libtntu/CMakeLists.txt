cmake_minimum_required(VERSION 3.5)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

project(libtntu)

add_library(libtntu
    ${CMAKE_CURRENT_SOURCE_DIR}/src/api.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/auth.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/http_client.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/http_response.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/html_node.cpp
)

target_include_directories(libtntu
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_CURRENT_SOURCE_DIR}/third_party/cpr/include
)

add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/third_party/cpr)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/third_party/HtmlParser)

target_link_libraries(libtntu PRIVATE HtmlParser::HtmlParser)
target_link_libraries(libtntu PRIVATE cpr::cpr)
