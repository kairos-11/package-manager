cmake_minimum_required(VERSION 3.16)
project(PackageManagerGUI)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_options("--coverage")
    add_link_options("--coverage")
endif()

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)


# Custom target that shows banner before building
add_custom_target(banner ALL
    COMMAND ${CMAKE_COMMAND} -E echo ""
    COMMAND ${CMAKE_COMMAND} -E echo "╔════════════════════════════════════════════════════╗"
    COMMAND ${CMAKE_COMMAND} -E echo "║4444444444444444444444444444444444444444444444444444║"
    COMMAND ${CMAKE_COMMAND} -E echo "║4444██╗44██╗4█████╗4██╗██████╗44██████╗4███████╗4444║"
    COMMAND ${CMAKE_COMMAND} -E echo "║4444██║4██╔╝██╔══██╗██║██╔══██╗██╔═══██╗██╔════╝4444║"
    COMMAND ${CMAKE_COMMAND} -E echo "║4444█████╔╝4███████║██║██████╔╝██║444██║███████╗4444║"
    COMMAND ${CMAKE_COMMAND} -E echo "║4444██╔═██╗4██╔══██║██║██╔══██╗██║444██║╚════██║4444║"
    COMMAND ${CMAKE_COMMAND} -E echo "║4444██║44██╗██║44██║██║██║44██║╚██████╔╝███████║4444║"
    COMMAND ${CMAKE_COMMAND} -E echo "║4444╚═╝44╚═╝╚═╝44╚═╝╚═╝╚═╝44╚═╝4╚═════╝4╚══════╝4444║"
    COMMAND ${CMAKE_COMMAND} -E echo "║4444444444444444444444444444444444444444444444444444║"
    COMMAND ${CMAKE_COMMAND} -E echo "║                                                    ║"
    COMMAND ${CMAKE_COMMAND} -E echo "║               Package Manager on C++               ║"
    COMMAND ${CMAKE_COMMAND} -E echo "╚════════════════════════════════════════════════════╝"
    COMMAND ${CMAKE_COMMAND} -E echo ""
    COMMENT "Building Package Manager GUI..."
)

# Find Qt6
find_package(Qt6 REQUIRED COMPONENTS Widgets)

# Simple GoogleTest setup
enable_testing()

find_package(GTest REQUIRED)

# Option 2: Or use FetchContent if GTest is not installed
# include(FetchContent)
# FetchContent_Declare(
#   googletest
#   URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
#   DOWNLOAD_EXTRACT_TIMESTAMP TRUE
# )
# FetchContent_MakeAvailable(googletest)

# Include directories for main application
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

# Source files for main application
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

# Main application executable
add_executable(PackageManagerGUI ${SOURCES})
target_link_libraries(PackageManagerGUI Qt6::Widgets)

# TESTING SECTION
# Source files for tests
set(TEST_SOURCES
    tests/package_tests.cpp
    tests/emptypackage_tests.cpp
    tests/packagerepository_tests.cpp
    tests/table_tests.cpp
    tests/packagemanagerservice_tests.cpp
)

# Model source files needed for tests
file(GLOB_RECURSE MODEL_SOURCES
    src/model/*.cpp
    src/model/**/*.cpp
    src/controller/*.cpp
)

# Create a test executable
add_executable(
    PackageManagerTests
    ${TEST_SOURCES}
    ${MODEL_SOURCES}
)

add_executable(benchmark_clean_unused
    benchmark/clean_unused.cpp
)

target_link_libraries(benchmark_clean_unused pthread)

# Include directories for tests
target_include_directories(PackageManagerTests PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/controller
    ${CMAKE_SOURCE_DIR}/src/model
    ${CMAKE_SOURCE_DIR}/src/model/entities
    ${CMAKE_SOURCE_DIR}/src/model/entities/interface
    ${CMAKE_SOURCE_DIR}/src/model/services
    ${CMAKE_SOURCE_DIR}/src/model/repository
)

# Link test executable with GoogleTest
if(TARGET GTest::GTest)
    # System GTest
    target_link_libraries(PackageManagerTests GTest::GTest GTest::Main)
elseif(TARGET gtest)
    # FetchContent GTest
    target_link_libraries(PackageManagerTests gtest gtest_main)
endif()

# Simple test addition (alternative to gtest_discover_tests)
add_test(NAME PackageManagerTests COMMAND PackageManagerTests)

# Custom target for easy test running
add_custom_target(run_tests
    COMMAND ./PackageManagerTests
    DEPENDS PackageManagerTests
    COMMENT "Running tests..."
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
)