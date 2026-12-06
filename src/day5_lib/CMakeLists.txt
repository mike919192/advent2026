
cmake_minimum_required(VERSION 3.13)

project(day5_lib)

add_library(day5_lib)

set_target_properties(day5_lib PROPERTIES LINKER_LANGUAGE CXX)

target_sources(
    day5_lib
    PRIVATE
        day5_lib.cpp
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS include
            FILES
                include/day5_lib/day5_lib.hpp
)

target_link_libraries(day5_lib PUBLIC day_types)
