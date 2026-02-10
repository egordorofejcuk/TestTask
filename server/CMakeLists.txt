cmake_minimum_required(VERSION 3.15)
project(server_app CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)

add_library(serverLib STATIC
    src/myServer.cpp
    src/clientThread.cpp
    src/mySignal.cpp
)

find_package(Threads REQUIRED)

target_include_directories(serverLib PUBLIC
    include
)

add_subdirectory(../libs/fileSystem ${CMAKE_BINARY_DIR}/fileSystem)

add_executable(server_app main.cpp)

target_link_libraries(server_app PUBLIC
    serverLib
    fileSystem
    Threads::Threads
)

set_target_properties(server_app PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/../..
)