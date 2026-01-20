cmake_minimum_required(VERSION 3.16)

project(JackCompiler CXX)
set(CMAKE_CXX_STANDARD 20)

# --------------------------------------------------
# Tools
# --------------------------------------------------
find_package(FLEX REQUIRED)
find_package(BISON REQUIRED)

# --------------------------------------------------
# Flex & Bison targets
# --------------------------------------------------

BISON_TARGET(
    Parser
    ${CMAKE_SOURCE_DIR}/src/parser.y
    ${CMAKE_BINARY_DIR}/parser.tab.cpp
    DEFINES_FILE ${CMAKE_BINARY_DIR}/parser.tab.hpp
)

FLEX_TARGET(
    Scanner
    ${CMAKE_SOURCE_DIR}/src/scanner.l
    ${CMAKE_BINARY_DIR}/lex.yy.cpp
)

ADD_FLEX_BISON_DEPENDENCY(Scanner Parser)

# --------------------------------------------------
# Compiler executable
# --------------------------------------------------
add_executable(JackCompiler
    ${BISON_Parser_OUTPUTS}
    ${FLEX_Scanner_OUTPUTS}
    src/ast.cpp
    src/main.cpp
    src/JackVMVisitor.cpp
)

# --------------------------------------------------
# Include paths
# --------------------------------------------------
target_include_directories(JackCompiler PRIVATE
    ${CMAKE_BINARY_DIR}
    ${CMAKE_SOURCE_DIR}/include
)

# --------------------------------------------------
# Compiler flags
# --------------------------------------------------
target_compile_options(JackCompiler PRIVATE
    -Wall
    -Wextra
    -Wno-unused-function
)

set_source_files_properties(
    ${BISON_Parser_OUTPUTS}
    ${FLEX_Scanner_OUTPUTS}
    PROPERTIES
    COMPILE_OPTIONS "-w"
)
