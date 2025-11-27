cmake_minimum_required(VERSION 3.20)
project(PackageManager)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find required packages
find_package(Threads REQUIRED)

# Collect all header files
file(GLOB_RECURSE HEADER_FILES
    "src/model/entities/*.h"
    "src/model/entities/interfaces/*.h"
    "src/model/entities/default/*.h"
    "src/model/repository/*.h"
    "src/model/services/*.h"
    "src/controller/*.h"
    "src/view/*.h"
)

# Add executable
add_executable(${PROJECT_NAME}
    main.cpp
    ${HEADER_FILES}
)

# Link libraries
target_link_libraries(${PROJECT_NAME}
    Threads::Threads
)

# Include directories
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)