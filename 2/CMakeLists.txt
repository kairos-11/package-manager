# CMakeLists.txt
# @file CMakeLists.txt
# @brief Файл конфигурации сборки проекта

# @brief Минимальная версия CMake
cmake_minimum_required(VERSION 3.20)

# @brief Имя проекта
project(lab2)

# @brief Установка стандартов C++
set(CMAKE_CXX_STANDARD 20)
SET(CMAKE_CXX_STANDARD_REQUIRED ON)

# @brief Добавление исполняемых файлов
add_executable(prog
        main.cpp
        lib/Container.cpp
        cli/cli.cpp
        io/io.cpp
)

# @brief Подключение заголовочных файлов
target_include_directories(prog PRIVATE
        lib
        cli
        io
)

# @brief Компиляционные флаги
target_compile_options(container_app PRIVATE
        -Wall
        -Wextra
        -pedantic
)