cmake_minimum_required(VERSION 3.30)
project(PA1)

set(CMAKE_CXX_STANDARD 17)

include_directories(.)

add_executable(PA1
    lex.cpp
    lex.h
    main.cpp)
