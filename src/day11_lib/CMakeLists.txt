
cmake_minimum_required(VERSION 3.13)

project(day11_lib)

add_library(day11_lib)

set_target_properties(day11_lib PROPERTIES LINKER_LANGUAGE CXX)

target_sources(
    day11_lib
    PRIVATE
        day11_lib.cpp
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS include
            FILES
                include/day11_lib/day11_lib.hpp
)

target_link_libraries(day11_lib PUBLIC day_types)
