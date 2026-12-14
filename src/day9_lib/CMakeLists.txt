
cmake_minimum_required(VERSION 3.13)

project(day9_lib)

add_library(day9_lib)

set_target_properties(day9_lib PROPERTIES LINKER_LANGUAGE CXX)

target_sources(
    day9_lib
    PRIVATE
        day9_lib.cpp
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS include
            FILES
                include/day9_lib/day9_lib.hpp
)

target_link_libraries(day9_lib PUBLIC day_types)
