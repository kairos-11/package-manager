# CMakeLists.txt
cmake_minimum_required(VERSION 3.20)
project(lab2)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_BUILD_TYPE Debug)

add_custom_target(ascii_art ALL
        COMMAND ${CMAKE_COMMAND} -E echo ""
        COMMAND ${CMAKE_COMMAND} -E echo "    o o o o o o o . . .   ______________________________ _____=======_||____"
        COMMAND ${CMAKE_COMMAND} -E echo "   o      _____           ||                            | |                 |"
        COMMAND ${CMAKE_COMMAND} -E echo " .][__n_n_|DD[  ====_____  |       made by kairos       | |                 |"
        COMMAND ${CMAKE_COMMAND} -E echo ">(________|__|_[_________]_|____________________________|_|_________________|"
        COMMAND ${CMAKE_COMMAND} -E echo "_/oo OOOOO oo\`  ooo   ooo  'o!o!o                  o!o!o\` 'o!o         o!o\`"
        COMMAND ${CMAKE_COMMAND} -E echo "-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-"
        COMMAND ${CMAKE_COMMAND} -E echo ""
        COMMENT "Building project..."
        VERBATIM
)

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

# Добавляем зависимость от ASCII арта
add_dependencies(prog ascii_art)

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
find_package(GTest QUIET)

if(GTest_FOUND)

    add_executable(tests
            tests/test_container.cpp
            tests/test_train.cpp
            ${LIB_SOURCES}
            tests/test_io.cpp
            tests/test_vector.cpp
            io/io.cpp
    )
    add_dependencies(tests ascii_art)

    target_include_directories(tests PRIVATE
            lib
            tests
            io
    )

    target_link_libraries(tests
            GTest::gtest
            GTest::gtest_main
            pthread
    )

    target_compile_options(tests PRIVATE
            -Wall
            -Wextra
            -pedantic
    )
    target_compile_options(tests PRIVATE --coverage)
    target_link_libraries(tests --coverage)
else()
    message(STATUS "Google Test не найден. Тесты не будут собраны.")
endif()