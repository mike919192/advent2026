
#include "day10_lib/day10_lib.hpp"
#include "day_types/day10_types.hpp"
#include "advent_lib/advent_lib.hpp"
#include "advent_port/advent_port.hpp"

namespace day10
{

struct map_node {
    char c{};
    int distance{};
};

int find_distance(advt::xy_map<std::vector<std::vector<map_node>>> &robot_map, const advt::xy_pos &pos)
{
    std::vector<advt::xy_pos> pos_stack;
    std::array<advt::xy_pos, 4> dirs{ advt::xy_right, advt::xy_down, advt::xy_left, advt::xy_up };
    pos_stack.push_back(pos);
    while (!pos_stack.empty()) {
        auto current_pos = pos_stack.back();
        pos_stack.pop_back();
        for (const auto &dir : dirs) {
            auto eval_pos = current_pos + dir;
            if (robot_map.at_pos(eval_pos).c == 'S') {
                return robot_map.at_pos(current_pos).distance + 1;
            }

            if (robot_map.at_pos(eval_pos).c == '.') {
                robot_map.at_pos(eval_pos).c = 'X';
                robot_map.at_pos(eval_pos).distance = robot_map.at_pos(current_pos).distance + 1;
                pos_stack.push_back(eval_pos);
            }
        }
    }
    ADVT_ASSERT(false, "S not found!");
}

int part1_distance(advt::xy_map<std::vector<std::vector<map_node>>> &robot_map)
{
    int total{};
    auto dim = advt::xy_pos{ robot_map.front().size(), robot_map.size() };
    //scan for '@'
    for (int y = 0; y < dim.y; ++y) {
        for (int x = 0; x < dim.x; ++x) {
            if (robot_map.at_pos(advt::xy_pos{ x, y }).c == '@') {
                total += find_distance(robot_map, advt::xy_pos{ x, y });
            }
        }
    }
    return total;
}

void solve_day(advt::file_reader &reader)
{
    std::vector<advt::xy_map<std::vector<std::vector<map_node>>>> robot_maps;
    robot_maps.emplace_back();

    for (str_line_t line; reader.read_line(line);) {
        if (line.empty()) {
            robot_maps.emplace_back();
        } else {
            robot_maps.back().emplace_back();
            for (auto c : line)
                robot_maps.back().back().emplace_back(c);
        }
    }

    int64_t part1_result{ 1 };

    for (auto &map : robot_maps)
        part1_result *= part1_distance(map);

    atl::println("Day 10:");
    atl::println("{}", part1_result);
}

}