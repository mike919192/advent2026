
cmake_minimum_required(VERSION 3.13)

project(day6_lib)

add_library(day6_lib)

set_target_properties(day6_lib PROPERTIES LINKER_LANGUAGE CXX)

target_sources(
    day6_lib
    PRIVATE
        day6_lib.cpp
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS include
            FILES
                include/day6_lib/day6_lib.hpp
)

target_link_libraries(day6_lib PUBLIC day_types)
