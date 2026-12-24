
cmake_minimum_required(VERSION 3.13)

project(day12_lib)

add_library(day12_lib)

set_target_properties(day12_lib PROPERTIES LINKER_LANGUAGE CXX)

target_sources(
    day12_lib
    PRIVATE
        day12_lib.cpp
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS include
            FILES
                include/day12_lib/day12_lib.hpp
)

target_link_libraries(day12_lib PUBLIC day_types)
