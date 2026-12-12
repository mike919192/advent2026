
cmake_minimum_required(VERSION 3.13)

project(day8_lib)

add_library(day8_lib)

set_target_properties(day8_lib PROPERTIES LINKER_LANGUAGE CXX)

target_sources(
    day8_lib
    PRIVATE
        day8_lib.cpp
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS include
            FILES
                include/day8_lib/day8_lib.hpp
)

target_link_libraries(day8_lib PUBLIC day_types)
