
cmake_minimum_required(VERSION 3.13)

project(day10_lib)

add_library(day10_lib)

set_target_properties(day10_lib PROPERTIES LINKER_LANGUAGE CXX)

target_sources(
    day10_lib
    PRIVATE
        day10_lib.cpp
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS include
            FILES
                include/day10_lib/day10_lib.hpp
)

target_link_libraries(day10_lib PUBLIC day_types)
