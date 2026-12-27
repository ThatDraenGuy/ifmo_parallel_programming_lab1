cmake_minimum_required(VERSION 3.23)

project(
    system-threads
    VERSION 0.0.1
    LANGUAGES CXX
)

include_directories(
    ${PROJECT_SOURCE_DIR}/include
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_COMPILER_WARNING_AS_ERROR ON)

file(GLOB SOURCES ${CMAKE_CURRENT_LIST_DIR}/src/*.cpp)

add_executable(${PROJECT_NAME} ${SOURCES})
