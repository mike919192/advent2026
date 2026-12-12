
#include "day8_lib/day8_lib.hpp"
#include "day_types/day8_types.hpp"
#include "advent_port/advent_port.hpp"
#include <cstddef>
#include <cstdint>

namespace day8
{

void solve_day(advt::file_reader &reader)
{
    std::string password;
    int start{};
    int length{};
    for (str_line_t line; reader.read_line(line);) {
        lines_views_t views;
        bool is_all_parsed = advt::get_token_list(line, views, ":", true);
        ADVT_ASSERT(is_all_parsed, "Did not parse all of string");

        if (views.at(0) == "Seed") {
            password = views.at(1).substr(1);
        } else if (views.at(0) == "Password start") {
            start = advt::to_arithmetic<int>(views.at(1).substr(1));
        } else if (views.at(0) == "Password length") {
            length = advt::to_arithmetic<int>(views.at(1).substr(1));
        }
    }

    int step{};

    while (password.length() < start + length) {
        for (int i = 2 * step; i >= step; --i) {
            char c = password.at(i);
            password.append(&c, 1);
        }

        ++step;
    }

    auto part1_result = std::string_view(password).substr(start - 1, length);

    atl::println("Day 8:");
    atl::println("{}", part1_result);
    //atl::println("{}", part2_result);
}

}