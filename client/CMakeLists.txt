cmake_minimum_required(VERSION 3.15)
project(client_app CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)

add_library(clientLib STATIC
    src/myClient.cpp
    src/myConnection.cpp
    src/myParser.cpp
    src/lateBinding.cpp
    src/mySignal.cpp
)

target_compile_definitions(clientLib PRIVATE
    LIB_PATH=${CMAKE_BINARY_DIR}/screenPrinter/screenPrinter.so
)


target_include_directories(clientLib PUBLIC
    include
)

add_subdirectory(../libs/fileSystem ${CMAKE_BINARY_DIR}/fileSystem)
add_subdirectory(../libs/screenPrinter ${CMAKE_BINARY_DIR}/screenPrinter)

add_executable(client_app main.cpp)

target_link_libraries(client_app PUBLIC
    clientLib
    fileSystem
    ${CMAKE_DL_LIBS}
)

add_dependencies(client_app screenPrinter)

set_target_properties(client_app PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/../..
)