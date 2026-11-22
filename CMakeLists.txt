
cmake_minimum_required(VERSION 3.13)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(advent)

# turn on warnings
add_compile_options(-Wall -Wextra -Wpedantic -Wconversion)

add_executable(advent src/main.cpp)

if(NOT DEFINED DAY OR DAY STREQUAL "")
    set(DAY "1;2;3;4;5;6;7;8;9;10;11;12")
endif()

foreach(X IN LISTS DAY)
    message(STATUS "Configuring day${X}")
    string(CONCAT day_source "src/day" ${X} ".cpp")
    string(CONCAT day_lib "day" ${X} "_lib")
    string(CONCAT day_lib_dir "src/day" ${X} "_lib")
    string(CONCAT day_define "DO_SOLVE_DAY" ${X})

    target_compile_definitions(advent PRIVATE ${day_define})
    target_sources(advent PRIVATE ${day_source})
    target_link_libraries(advent ${day_lib})
    add_subdirectory(${day_lib_dir})
endforeach()

add_subdirectory(src/day_types)
add_subdirectory(src/advent_lib)
add_subdirectory(src/pc_port)
