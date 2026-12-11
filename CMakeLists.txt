cmake_minimum_required(VERSION 3.16)

project(WebServer LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


add_executable(WebServer

    # Main
    src/main.cpp
    src/main_server/src/main_server.cpp
    src/main_server/src/request_router.cpp

    # File reader
    src/file_reader/src/file_reader.cpp
    src/file_reader/src/source_file.cpp
)



target_include_directories(WebServer PUBLIC

    src/file_reader/include
    src/main_server/include

)



target_compile_definitions(WebServer PUBLIC
    PROJECT_ROOT_DIR="${CMAKE_SOURCE_DIR}"
)

target_compile_options(WebServer PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)
