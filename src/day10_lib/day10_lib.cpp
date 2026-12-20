
#include "day10_lib/day10_lib.hpp"
#include "day_types/day10_types.hpp"
#include "advent_lib/advent_lib.hpp"
#include "advent_port/advent_port.hpp"

namespace day10
{
struct part2_branch {
    std::vector<advt::xy_pos> pos;
    int count{};

    bool operator==(const part2_branch &) const = default;
};
}

template <>
struct atl::hash<std::vector<advt::xy_pos>> {
    size_t operator()(const std::vector<advt::xy_pos> &k) const
    {
        // Compute individual hash values for fields
        // and combine them using XOR
        // and bit shifting:
        size_t h{};
        for (size_t i; i < k.size(); i++) {
            h ^= (hash<advt::xy_pos>{}(k.at(i)) << i);
        }

        return h;
    }
};

namespace day10
{

struct map_node {
    char c{};
    int distance{};
};

void print_map(const advt::xy_map<std::vector<std::vector<map_node>>> &robot_map)
{
    for (const auto &row : robot_map) {
        for (const auto &node : row) {
            atl::print("{}", node.c);
        }
        atl::println();
    }
    atl::println();
}

void print_map2(const advt::xy_map<std::vector<std::vector<map_node>>> &robot_map,
                const std::vector<advt::xy_pos> &robot_pos)
{
    auto dim = advt::xy_pos{ robot_map.front().size(), robot_map.size() };
    for (int y = 0; y < dim.y; ++y) {
        for (int x = 0; x < dim.x; ++x) {
            auto pos = advt::xy_pos{ x, y };
            if (std::ranges::any_of(robot_pos, [&pos](auto &a) { return a == pos; }))
                atl::print("{}", 'X');
            else
                atl::print("{}", robot_map.at_pos(pos).c);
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

int part1_distance(advt::xy_map<std::vector<std::vector<map_node>>> &robot_map)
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

int broadcast_robots(advt::xy_map<std::vector<std::vector<map_node>>> &robot_map,
                     const std::vector<advt::xy_pos> &robot_pos)
{
    int distance{ -1 };
    std::queue<part2_branch> pos_fifo;
    std::array<advt::xy_pos, 4> dirs{ advt::xy_right, advt::xy_down, advt::xy_left, advt::xy_up };
    std::unordered_map<std::vector<advt::xy_pos>, int> previous_states;
    previous_states[robot_pos]++;
    int best_distance{ 999999 };
    int threshold{ 30 };

    pos_fifo.emplace(robot_pos);
    while (!pos_fifo.empty()) {
        auto current_pos = pos_fifo.front();
        if (std::ranges::all_of(current_pos.pos, [&robot_map](auto &a) { return robot_map.at_pos(a).c == 'S'; }))
            return current_pos.count;
        //print_map2(robot_map, current_pos.pos);
        //atl::println("{}", current_pos.count);
        pos_fifo.pop();
        for (const auto &dir : dirs) {
            auto mod_pos = current_pos;
            int sum{};
            for (auto &pos : mod_pos.pos) {
                //robot_map.at_pos(pos).c = '.';
                auto eval_pos = pos + dir;
                if (robot_map.at_pos(eval_pos).c != '#') {
                    sum += robot_map.at_pos(eval_pos).distance;
                    //atl::println("{}", cost);
                    pos = eval_pos;
                } else
                    sum += robot_map.at_pos(pos).distance;
            }
            if (sum < best_distance + threshold) {
                if (!previous_states.contains(mod_pos.pos)) {
                    if (sum < best_distance)
                        best_distance = sum;
                    //print_map2(robot_map, mod_pos.pos);
                    pos_fifo.emplace(mod_pos.pos, mod_pos.count + 1);
                    previous_states[mod_pos.pos]++;
                }
            }
        }
    }
    ADVT_ASSERT(distance != -1, "S not found!");
    return distance;
}

int part2_distance(advt::xy_map<std::vector<std::vector<map_node>>> &robot_map)
{
    std::vector<advt::xy_pos> robot_pos;
    auto dim = advt::xy_pos{ robot_map.front().size(), robot_map.size() };
    size_t count{};
    print_map(robot_map);
    //scan for '@'
    for (int y = 0; y < dim.y; ++y) {
        for (int x = 0; x < dim.x; ++x) {
            if (robot_map.at_pos(advt::xy_pos{ x, y }).c == '@') {
                robot_pos.push_back(advt::xy_pos{ x, y });
                ++count;
            }
        }
    }
    return broadcast_robots(robot_map, robot_pos);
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
    atl::println("{}", part2_result);
}

}
