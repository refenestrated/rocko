cmake_minimum_required(VERSION 3.10)

project(rocko)

add_executable(rocko main.cpp)
target_include_directories(rocko PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/vendored")

install(TARGETS rocko RUNTIME DESTINATION bin)
