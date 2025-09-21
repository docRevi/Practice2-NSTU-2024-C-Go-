cmake_minimum_required(VERSION 3.30)
project(Practice2)

set(CMAKE_CXX_STANDARD 20)

add_executable(Practice2 main.cpp
        mathUtils.cpp
        mathUtils.h
        mathFuncs.cpp
        mathFuncs.h
        "menuUtils.cpp"
        "menuUtils.h"
        PrintUtils.cpp
        PrintUtils.h)
