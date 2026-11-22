
cmake_minimum_required(VERSION 3.13)

project(day1_lib)

add_library(day1_lib)

set_target_properties(day1_lib PROPERTIES LINKER_LANGUAGE CXX)

target_sources(
    day1_lib
    PRIVATE
        day1_lib.cpp
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS include
            FILES
                include/day1_lib/day1_lib.hpp
)

target_link_libraries(day1_lib PUBLIC day_types)
