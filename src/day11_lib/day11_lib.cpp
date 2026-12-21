
#include "day11_lib/day11_lib.hpp"
#include "day_types/day11_types.hpp"
#include "advent_lib/advent_lib.hpp"
#include "advent_port/advent_port.hpp"

namespace day11
{

void solve_day(advt::file_reader &reader)
{
    int64_t part1_result{ 2026 };
    for (str_line_t line; reader.read_line(line);) {
        std::vector<std::string_view> views;
        bool is_all_parsed = advt::get_token_list(line, views, " ", true);
        ADVT_ASSERT(is_all_parsed, "Did not parse all of string");

        //first check for if
        if (views.size() == 9) {
            auto if_value = advt::to_arithmetic<int64_t>(views.at(8));
            if (views.at(7) == "<") {
                if (part1_result >= if_value)
                    continue;
            } else {
                if (part1_result <= if_value)
                    continue;
            }
        }

        if (views.at(3) == "+") {
            int64_t value = advt::to_arithmetic<int64_t>(views.at(4));
            part1_result += value;
        } else {
            int64_t value = advt::to_arithmetic<int64_t>(views.at(2));
            part1_result = value - part1_result;
        }
    }

    atl::println("Day 11:");
    atl::println("{}", part1_result);
    //atl::println("{}", part2_result);
}

}
