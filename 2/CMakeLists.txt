# CMakeLists.txt
cmake_minimum_required(VERSION 3.20)
project(lab2)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# === Общие исходники библиотеки ===
set(LIB_SOURCES
        lib/Container/Container.cpp
        lib/Train/Train.cpp
)

set(LIB_HEADERS
        lib/Container/Container.h
        lib/Container/CargoCategory.h
        lib/Train/Train.h
        lib/Vector/MyVector.h
)

# === Основная программа ===
add_executable(prog
        main.cpp
        cli/cli.cpp
        io/io.cpp
        ${LIB_SOURCES}
)

target_include_directories(prog PRIVATE
        lib
        cli
        io
)

target_compile_options(prog PRIVATE
        -Wall
        -Wextra
        -pedantic
)

# === Тесты ===
find_package(GTest QUIET)  # QUIET — не падать, если нет gtest

if(GTest_FOUND)
    add_executable(container_tests
            tests/test_container.cpp
            tests/test_train.cpp
            ${LIB_SOURCES}
            tests/test_io.cpp
            io/io.cpp
    )

    target_include_directories(container_tests PRIVATE
            lib
            tests
            io
    )

    target_link_libraries(container_tests
            GTest::gtest
            GTest::gtest_main
            pthread
    )

    target_compile_options(container_tests PRIVATE
            -Wall
            -Wextra
            -pedantic
    )
else()
    message(STATUS "Google Test не найден. Тесты не будут собраны.")
endif()