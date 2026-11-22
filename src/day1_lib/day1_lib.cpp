
#include "day1_lib/day1_lib.hpp"
#include "day_types/day1_types.hpp"
#include "advent_port/advent_port.hpp"

namespace day1
{

void solve_day(advt::file_reader &reader)
{
    day1::safe_part1 safe{ .current_position = 50 };
    day1::safe_part2_2 safe2{ .current_position = 50 };

    for (str_line_t line; reader.read_line(line);) {
        char dir = line[0];
        auto rotation = advt::to_arithmetic<int>(atl::string_view(line).substr(1));

        if (dir == 'L')
            rotation *= -1;

        safe.turn(rotation);
        safe2.turn(rotation);
    }

    atl::println("Day 1:");
    atl::println("{}", safe.count_zero);
    atl::println("{}", safe2.count_zero);
}

}
