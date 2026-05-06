cmake_minimum_required(VERSION 3.15)
project(okie)

set(CMAKE_CXX_STANDARD 20)

add_library(okie INTERFACE)

target_include_directories(okie INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(example examples/main.cpp)
target_link_libraries(example PRIVATE okie)
