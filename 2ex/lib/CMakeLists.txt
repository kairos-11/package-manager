cmake_minimum_required(VERSION 3.16)

project(lab_2)

find_package(Catch2 REQUIRED)

set(CMAKE_C_COMPILER "/usr/bin/gcc")
set(CMAKE_CXX_COMPILER "/usr/bin/g++")

set(CMAKE_CXX_STANDARD 20)


add_compile_options(--coverage)
add_link_options(--coverage)


add_executable(main
    main.cpp
    recource.cpp
    table_recource.cpp
)

add_executable(tests
    tests.cpp
    recource.cpp
    table_recource.cpp
)

target_link_libraries(tests PRIVATE Catch2::Catch2WithMain)