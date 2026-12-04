
cmake_minimum_required(VERSION 3.13)

project(day3_lib)

add_library(day3_lib)

set_target_properties(day3_lib PROPERTIES LINKER_LANGUAGE CXX)

target_sources(
    day3_lib
    PRIVATE
        day3_lib.cpp
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS include
            FILES
                include/day3_lib/day3_lib.hpp
)

target_link_libraries(day3_lib PUBLIC day_types)
