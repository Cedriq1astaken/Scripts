cmake_minimum_required(VERSION 3.30)
project(PA3)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(PA3
        lex.cpp
    lex.h
    parser.cpp
    parserInt.h
    prog3.cpp
    val.cpp
)
