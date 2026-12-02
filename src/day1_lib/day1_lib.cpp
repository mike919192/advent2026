
#include "day1_lib/day1_lib.hpp"
#include "day_types/day1_types.hpp"
#include "advent_port/advent_port.hpp"

namespace day1
{

void solve_day(advt::file_reader &reader)
{
    id_count_map_t id_count_map;

    for (str_line_t line; reader.read_line(line);) {
        auto id = advt::to_arithmetic<uint64_t>(line);

        if (!id_count_map.contains(id))
            id_count_map[id] = 1;
        else
            id_count_map[id] += 1;
    }

    uint64_t part1_result{ 1 };
    uint64_t part2_result{ 1 };
    for (int i = 0; i < 3; ++i) {
        {
            auto max = atl::max_element(id_count_map.begin(), id_count_map.end(),
                                        [](auto a, auto b) { return a.second < b.second; });
            ADVT_ASSERT(max != id_count_map.end(), "Max not found!");
            part1_result *= (*max).first;
            id_count_map.erase(max);
        }
        {
            auto min = atl::min_element(id_count_map.begin(), id_count_map.end(),
                                        [](auto a, auto b) { return a.second < b.second; });
            ADVT_ASSERT(min != id_count_map.end(), "Min not found!");
            part2_result *= (*min).first;
            id_count_map.erase(min);
        }
    }

    atl::println("Day 1:");
    atl::println("{}", part1_result);
    atl::println("{}", part2_result);
}

}
