
cmake_minimum_required(VERSION 3.13)

project(day_types)

add_library(day_types)

set_target_properties(day_types PROPERTIES LINKER_LANGUAGE CXX)

target_sources(
    day_types
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS include
            FILES
                include/day_types/day1_types.hpp
                include/day_types/day2_types.hpp
                include/day_types/day3_types.hpp
                include/day_types/day4_types.hpp
                include/day_types/day5_types.hpp
                include/day_types/day6_types.hpp
                include/day_types/day7_types.hpp
                include/day_types/day8_types.hpp
                include/day_types/day9_types.hpp
                include/day_types/day10_types.hpp
                include/day_types/day11_types.hpp
                include/day_types/day12_types.hpp
)

target_link_libraries(day_types PUBLIC advent_lib)
