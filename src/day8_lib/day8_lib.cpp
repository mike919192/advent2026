
#include "day8_lib/day8_lib.hpp"
#include "day_types/day8_types.hpp"
#include "advent_lib/advent_lib.hpp"
#include "advent_port/advent_port.hpp"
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

void solve_password(uint64_t start_offset, atl::string_view password, uint64_t start, uint64_t length,
                    string_t<31> &result)
{
    for (uint64_t i = 0; i < length; ++i) {
        uint64_t index = start - 1 + i + start_offset;
        while (index >= password.length()) {
            double step = (sqrt(1 - 4 * (password.length() * 2 - 2 * index)) - 1) / 2;
            uint64_t step_down = static_cast<int64_t>(floor(step));
            uint64_t step_up = step_down + 1;
            uint64_t end_index = step_up * (step_up + 1) / 2 + password.length();
            uint64_t rel_index = end_index - index - 1;
            uint64_t start_index = step_down;
            index = start_index + rel_index;
        }
        result.append(&password.at(static_cast<size_t>(index)), 1);
    }
}
}

void solve_day(advt::file_reader &reader)
{
    string_t<8> password;
    int64_t start{};
    int64_t length{};
    for (string_t<31> line; reader.read_line(line);) {
        vector_t<atl::string_view, 2> views;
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

    string_t<31> part1_result;
    solve_password(0, password, start, length, part1_result);
    string_t<31> part2_result;
    solve_password(100000000000000, password, start, length, part2_result);

    atl::println("Day 81:");
    atl::println("{}", part1_result);
    atl::println("{}", part2_result);
}

}