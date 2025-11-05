cmake_minimum_required(VERSION 3.20)

project(lab1)

set(CMAKE_CXX_STANDARD 20)
SET(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-std=c++20)

add_executable(prog
        main.cpp
        student/student.cpp
        menu/menu.cpp
        io/io.cpp
        io/io.h
        menu/menu.h
        student/student.h
)

set(CMAKE_VERBOSE_MAKEFILE ON)