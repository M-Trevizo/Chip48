cmake_minimum_required(VERSION 4.1)
project(Chip48)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)

add_executable(Chip48 main.cpp
        src/application.cpp
        include/application.hpp
        src/cpu.cpp
        include/cpu.hpp
)

target_link_libraries(Chip48 PRIVATE SDL3::SDL3)