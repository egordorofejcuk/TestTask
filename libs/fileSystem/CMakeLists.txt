add_library(fileSystem STATIC
    src/fileSystem.cpp
)

target_include_directories(fileSystem PUBLIC 
    include
)