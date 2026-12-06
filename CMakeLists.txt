cmake_minimum_required(VERSION 3.16)

project(MyCppProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(MyCppProject
    src/main.cpp
    src/greeting.cpp
)

target_include_directories(MyCppProject PRIVATE include)
