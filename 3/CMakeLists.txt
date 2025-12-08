cmake_minimum_required(VERSION 3.16)
project(PackageManagerGUI)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

include_directories(
    src
    src/controller
    src/model
    src/model/entities
    src/model/entities/interface
    src/model/services
    src/model/repository
    src/view/qt
)

file(GLOB_RECURSE SOURCES
    src/view/qt/*.cpp
    src/view/qt/*.h
    src/controller/*.cpp
    src/controller/*.h
    src/model/*.cpp
    src/model/*.h
    src/model/**/*.cpp
    src/model/**/*.h
)

add_executable(PackageManagerGUI ${SOURCES})

target_link_libraries(PackageManagerGUI Qt6::Widgets)
