cmake_minimum_required(VERSION 3.10)
project(Helios CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Werror")

# Include directories
include_directories(${PROJECT_SOURCE_DIR}/src)

# Common source files
set(COMMON_SOURCES
    src/registers.cpp
)

# Source files for assembler
set(ASSEMBLER_SOURCES
    src/main.cpp
    src/lexer.cpp
    src/parser.cpp
    src/assembler.cpp
    src/elf_writer.cpp
    ${COMMON_SOURCES}
)

# Source files for linker
set(LINKER_SOURCES
    src/main.cpp
    src/linker.cpp
    src/elf_writer.cpp
    ${COMMON_SOURCES}
)

# Assembler executable
add_executable(helios-as ${ASSEMBLER_SOURCES})

# Linker executable
add_executable(helios-ld ${LINKER_SOURCES})

# Test executables
add_executable(test_lexer
    src/test_lexer.cpp
    src/lexer.cpp
    ${COMMON_SOURCES}
)
