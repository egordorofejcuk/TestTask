add_library(fileSystem STATIC
    src/fileSystem.cpp
    src/readFile.cpp
    src/writeFile.cpp
)

target_include_directories(fileSystem PUBLIC 
    include
)