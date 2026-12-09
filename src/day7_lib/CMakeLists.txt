
cmake_minimum_required(VERSION 3.13)

project(day7_lib)

add_library(day7_lib)

set_target_properties(day7_lib PROPERTIES LINKER_LANGUAGE CXX)

target_sources(
    day7_lib
    PRIVATE
        day7_lib.cpp
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS include
            FILES
                include/day7_lib/day7_lib.hpp
)

target_link_libraries(day7_lib PUBLIC day_types)
