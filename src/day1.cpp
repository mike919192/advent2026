
#include "day1_lib/day1_lib.hpp"
#include "advent_port/advent_port.hpp"

void solve_day1()
{
    auto reader = advt::file_reader("data/day1/input.txt");

    day1::solve_day(reader);
}
