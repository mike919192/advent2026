
#include "day2_lib/day2_lib.hpp"
#include "day_types/day2_types.hpp"
#include "advent_port/advent_port.hpp"

namespace day2
{

void solve_day(advt::file_reader &reader)
{
    color_map_t color_map = {
        { 'r', 0 }, { 'o', 1 }, { 'y', 2 }, { 'g', 3 }, { 'b', 4 }, { 'v', 5 },
    };

    int part1_result{ 0 };

    for (char ch; reader.read_char(ch);) {
        //skip whitespace
        if (!color_map.contains(ch))
            continue;

        int next_pos = color_map.at(ch);
        int diff = next_pos - (part1_result % 6);
        if (diff < 1)
            diff += 6;
        part1_result += diff;
    }

    atl::println("Day 2:");
    atl::println("{}", part1_result);
    //atl::println("{}", part2_result);
}

}
