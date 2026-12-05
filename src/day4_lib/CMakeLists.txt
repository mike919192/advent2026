
cmake_minimum_required(VERSION 3.13)

project(day4_lib)

add_library(day4_lib)

set_target_properties(day4_lib PROPERTIES LINKER_LANGUAGE CXX)

target_sources(
    day4_lib
    PRIVATE
        day4_lib.cpp
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS include
            FILES
                include/day4_lib/day4_lib.hpp
)

target_link_libraries(day4_lib PUBLIC day_types)
