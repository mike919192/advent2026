
cmake_minimum_required(VERSION 3.13)

project(advent_port)

add_library(advent_port)

set_target_properties(advent_port PROPERTIES LINKER_LANGUAGE CXX)

target_sources(
    advent_port
    PRIVATE
        src/etl_putchar.cpp
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS include
            FILES
                include/advent_port/advent_pico.h
                include/advent_port/advent_port.hpp
)

target_link_libraries(advent_port PUBLIC etl::etl)
target_link_libraries(advent_port PUBLIC pico_stdlib)
