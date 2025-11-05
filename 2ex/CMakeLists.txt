cmake_minimum_required(VERSION 3.20)

project(ResourceManager)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)



set(LIB_SOURCES
        lib/recource.cpp
        lib/table_recource.cpp
)

add_library(resource_lib STATIC ${LIB_SOURCES})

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

target_include_directories(resource_lib PUBLIC lib)


set(APP_SOURCES
        app.cpp
        cli/cli.cpp
        io/io.cpp
)

add_executable(app ${APP_SOURCES})

target_link_libraries(app resource_lib)

target_include_directories(app PUBLIC app)
add_dependencies(app ascii_art)