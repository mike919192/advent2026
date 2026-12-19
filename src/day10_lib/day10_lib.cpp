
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

void print_map(const advt::xy_map<std::vector<std::vector<map_node>>> &robot_map)
{
    for (const auto & row : robot_map) {
        for (const auto & node : row) {
            atl::print("{}", node.c);
        }
        atl::println();
    }
    atl::println();
}

int find_distance(advt::xy_map<std::vector<std::vector<map_node>>> &robot_map, const advt::xy_pos &pos)
{
    print_map(robot_map);
    int distance{ -1 };
    advt::xy_pos robot_pos;
    std::queue<advt::xy_pos> pos_fifo;
    std::array<advt::xy_pos, 4> dirs{ advt::xy_right, advt::xy_down, advt::xy_left, advt::xy_up };
    pos_fifo.push(pos);
    while (!pos_fifo.empty()) {
        auto current_pos = pos_fifo.front();
        pos_fifo.pop();
        for (const auto &dir : dirs) {
            auto eval_pos = current_pos + dir;
            if (robot_map.at_pos(eval_pos).c == '@') {
                distance = robot_map.at_pos(current_pos).distance + 1;
                robot_pos = eval_pos;
                robot_map.at_pos(eval_pos).c = ',';
                robot_map.at_pos(eval_pos).distance = distance;
                pos_fifo.push(eval_pos);
            }

            if (robot_map.at_pos(eval_pos).c == '.') {
                robot_map.at_pos(eval_pos).c = ',';
                robot_map.at_pos(eval_pos).distance = robot_map.at_pos(current_pos).distance + 1;
                pos_fifo.push(eval_pos);
            }
        }
    }
    ADVT_ASSERT(distance != -1, "S not found!");
    robot_map.at_pos(robot_pos).c = '@';
    print_map(robot_map);
    return distance;
}

int part1_distance(advt::xy_map<std::vector<std::vector<map_node>>>& robot_map)
{
    int total{};
    auto dim = advt::xy_pos{ robot_map.front().size(), robot_map.size() };
    //scan for 'S'
    for (int y = 0; y < dim.y; ++y) {
        for (int x = 0; x < dim.x; ++x) {
            if (robot_map.at_pos(advt::xy_pos{ x, y }).c == 'S') {
                total += find_distance(robot_map, advt::xy_pos{ x, y });
            }
        }
    }
    return total;
}

struct part2_branch{
    advt::xy_pos pos;
    int count{};
};

//this isnt the right approach
//instead do DFS but only add to the stack if the 3 xy pos have not been tried before.
//use an unordered map and the 3 xy pos are the key, the value is the number of steps
int broadcast_robots(advt::xy_map<std::vector<std::vector<map_node>>> &robot_map, const std::vector<advt::xy_pos>& robot_pos)
{
    int distance{ -1 };
    std::vector<part2_branch> pos_stack;
    std::array<advt::xy_pos, 4> dirs{ advt::xy_right, advt::xy_down, advt::xy_left, advt::xy_up };
    std::vector<advt::xy_pos> original_pos = robot_pos;
    pos_stack.emplace_back(advt::xy_pos{});
    while (!pos_stack.empty()) {
        auto relative_pos = pos_stack.back();
        print_map(robot_map);
        pos_stack.pop_back();
        for (const auto &dir : dirs) {
            bool try_it {};
            for (const auto & pos : original_pos) {
                auto current_pos = relative_pos.pos + pos;
                robot_map.at_pos(current_pos).c = '.';
                auto eval_pos = current_pos + dir;
                if (robot_map.at_pos(eval_pos).c != '#') {
                    int test = robot_map.at_pos(eval_pos).distance;
                    int test2 = robot_map.at_pos(current_pos).distance;
                    int cost = test2 - test;
                    try_it |= cost > 0;
                    atl::println("{}", cost);
                }
            }
            if (try_it)
                pos_stack.emplace_back(relative_pos.pos + dir, relative_pos.count + 1);
        }
    }
    ADVT_ASSERT(distance != -1, "S not found!");
    return distance;
}

int part2_distance(advt::xy_map<std::vector<std::vector<map_node>>> &robot_map)
{
    std::vector<advt::xy_pos> robot_pos;
    int total{};
    auto dim = advt::xy_pos{ robot_map.front().size(), robot_map.size() };
    //scan for '@'
    for (int y = 0; y < dim.y; ++y) {
        for (int x = 0; x < dim.x; ++x) {
            if (robot_map.at_pos(advt::xy_pos{ x, y }).c == '@') {
                robot_pos.push_back(advt::xy_pos{ x, y });
            }
        }
    }
    broadcast_robots(robot_map, robot_pos);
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
    int64_t part2_result{ 1 };

    for (auto &map : robot_maps)
        part1_result *= part1_distance(map);

    for (auto &map : robot_maps)
        part2_result *= part2_distance(map);

    atl::println("Day 10:");
    atl::println("{}", part1_result);
}

}