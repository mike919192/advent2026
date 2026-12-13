
#include "day8_lib/day8_lib.hpp"
#include "day_types/day8_types.hpp"
#include "advent_port/advent_port.hpp"
#include <cstddef>
#include <cstdint>

namespace day8
{

namespace
{
//The forward calculation from index of starting password to end password is, uses triangular number
//i_end = 1 + 2 + 3 + ... + step_n + i_start
//i_end = (step_n * (step_n + 1) / 2) + i_start
//solve for inverse using quadratic formula

//Algorithm pseudocode
//Nth letter, -1 for index
//Inverse calculation for step number
//Round up step number and forward calculate for end index
//End index - index - 1 for relative index (within the step)
//Round down step number for the start index
//Next iteration index is start + relative

void solve_password(int64_t start_offset, std::string_view password, int64_t start, int64_t length, std::string &result)
{
    for (int64_t i = 0; i < length; ++i) {
        int64_t index = start - 1 + i + start_offset;
        while (index >= password.length()) {
            double step = (std::sqrt(1 - 4 * (password.length() * 2 - 2 * index)) - 1) / 2;
            int64_t step_down = static_cast<int64_t>(std::floor(step));
            int64_t step_up = step_down + 1;
            int64_t end_index = step_up * (step_up + 1) / 2 + password.length();
            int64_t rel_index = end_index - index - 1;
            int64_t start_index = step_down;
            index = start_index + rel_index;
        }
        result.append(&password.at(index), 1);
    }
}
}

void solve_day(advt::file_reader &reader)
{
    std::string password;
    int64_t start{};
    int64_t length{};
    for (str_line_t line; reader.read_line(line);) {
        lines_views_t views;
        bool is_all_parsed = advt::get_token_list(line, views, ":", true);
        ADVT_ASSERT(is_all_parsed, "Did not parse all of string");

        if (views.at(0) == "Seed") {
            password = views.at(1).substr(1);
        } else if (views.at(0) == "Password start") {
            start = advt::to_arithmetic<int64_t>(views.at(1).substr(1));
        } else if (views.at(0) == "Password length") {
            length = advt::to_arithmetic<int64_t>(views.at(1).substr(1));
        }
    }

        std::string part1_result;
    solve_password(0, password, start, length, part1_result);
    std::string part2_result;
    solve_password(100000000000000, password, start, length, part2_result);

    atl::println("Day 81:");
    atl::println("{}", part1_result);
    atl::println("{}", part2_result);
}

}