
cmake_minimum_required(VERSION 3.13)

project(advent_lib)

add_library(advent_lib)

set_target_properties(advent_lib PROPERTIES LINKER_LANGUAGE CXX)

target_sources(
    advent_lib
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS include
            FILES
                include/advent_lib/advent_lib.hpp
)

target_link_libraries(advent_lib PUBLIC advent_port)
