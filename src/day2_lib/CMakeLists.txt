
cmake_minimum_required(VERSION 3.13)

project(day2_lib)

add_library(day2_lib)

set_target_properties(day2_lib PROPERTIES LINKER_LANGUAGE CXX)

target_sources(
    day2_lib
    PRIVATE
        day2_lib.cpp
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS include
            FILES
                include/day2_lib/day2_lib.hpp
)

target_link_libraries(day2_lib PUBLIC day_types)
