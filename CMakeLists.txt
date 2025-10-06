cmake_minimum_required(VERSION 3.10)
project(MyCppProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQURIED ON)

add_subdirectory(libs/ik)

add_executable(myapp src/main.cpp)

target_link_libraries(myapp PRIVATE ik)
