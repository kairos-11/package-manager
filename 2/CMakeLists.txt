cmake_minimum_required(VERSION 3.20)

project(lab2)

set(CMAKE_CXX_STANDARD 20)
SET(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-std=c++20)

add_executable(prog
        main.cpp
        lib/CargoCategory.h
        lib/Container.cpp
        lib/Container.h
        cli/cli.cpp
        cli/cli.h
        io/io.cpp
        io/io.h
)

set(CMAKE_VERBOSE_MAKEFILE ON)