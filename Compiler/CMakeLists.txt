cmake_minimum_required(VERSION 3.16)
project(CompilerProject CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(compiler
    main.cpp
    CompilerPt1/LexAnalyzer.cpp
    CompilerPt2/SyntaxAnalyzer.cpp
)
