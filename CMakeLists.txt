cmake_minimum_required(VERSION 3.20)
project(CppStudy LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

find_package(Threads REQUIRED)

include(cmake/StudyHelpers.cmake)

add_subdirectory(standards)
add_subdirectory(stdlib)
add_subdirectory(practice)
