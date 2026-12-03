
#include "day2_lib/day2_lib.hpp"
#include "day_types/day2_types.hpp"
#include "advent_port/advent_port.hpp"

namespace day2
{

int robot_move(int current_pos, int next_pos)
{
    int diff = next_pos - (current_pos % 6);
    if (diff < 1)
        diff += 6;
    return current_pos + diff;
}

void part2_robot_move(int& current_pos, char ch, const color_map_t & color_count_map, const color_map_t & color_map)
{
    if (color_count_map.contains(ch)) {
        int num_ch = color_count_map.at(ch);
        current_pos = robot_move(current_pos, color_map.at(ch));
        current_pos += 6 * (num_ch - 1);
    }
}

int part2_calc_distance(const color_map_t & color_count_map, const color_map_t & color_map)
{
    int current_pos{ 0 };
    part2_robot_move(current_pos, 'r', color_count_map, color_map);
    part2_robot_move(current_pos, 'v', color_count_map, color_map);
    part2_robot_move(current_pos, 'b', color_count_map, color_map);
    part2_robot_move(current_pos, 'g', color_count_map, color_map);
    part2_robot_move(current_pos, 'y', color_count_map, color_map);
    part2_robot_move(current_pos, 'o', color_count_map, color_map);
        
    return current_pos;
}

void solve_day(advt::file_reader &reader)
{
    color_map_t color_map = {
        { 'r', 0 }, { 'o', 1 }, { 'y', 2 }, { 'g', 3 }, { 'b', 4 }, { 'v', 5 },
    };

    color_map_t color_count_map;

    int part1_result{ 0 };

    for (char ch; reader.read_char(ch);) {
        //skip whitespace
        if (!color_map.contains(ch))
            continue;

        part1_result = robot_move(part1_result, color_map.at(ch));

        //count up the number of each color for part 2
        color_count_map[ch]++;
    }

    int part2_result = part2_calc_distance(color_count_map, color_map);

    atl::println("Day 2:");
    atl::println("{}", part1_result);
    atl::println("{}", part2_result);
}

}
