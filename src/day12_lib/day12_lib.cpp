
#include "day12_lib/day12_lib.hpp"
#include "day_types/day12_types.hpp"
#include "advent_lib/advent_lib.hpp"
#include "advent_port/advent_port.hpp"

namespace day12
{

struct room_cost_key {
    char label{};
    int recursion{};

    bool operator==(const room_cost_key &) const = default;
};

}

template <>
struct atl::hash<day12::room_cost_key> {
    size_t operator()(const day12::room_cost_key &k) const
    {
        // Compute individual hash values for fields
        // and combine them using XOR
        // and bit shifting:

        return hash<char>{}(k.label) ^ (hash<int>{}(k.recursion) << 1U);
    }
};

namespace day12
{

struct room {
    advt::xy_map<std::vector<std::vector<char>>> recursive_map;
    advt::xy_map<std::vector<std::vector<char>>> mundane_map;
};

std::tuple<int64_t, int64_t> calc_dim(const room &r, int recursions)
{
    int64_t dim = r.recursive_map.size();
    int64_t original_dim = dim;

    for (int i = 0; i < recursions + 1; i++)
        dim *= original_dim;

    return { original_dim, dim };
}

char at_pos(const std::unordered_map<char, room> &room_map, const advt::xy_pos<int64_t> &pos, int64_t original_dim,
            int64_t dim, int recursions, char room_label)
{
    auto calc_pos1 = pos;
    auto next_pos = pos;
    char next_label = room_label;
    for (int i = 0; i < recursions + 1; i++) {
        dim /= original_dim;
        calc_pos1 = next_pos;
        next_pos.x = calc_pos1.x % dim;
        next_pos.y = calc_pos1.y % dim;
        calc_pos1.x /= dim;
        calc_pos1.y /= dim;

        next_label = room_map.at(next_label).recursive_map.at_pos(calc_pos1);
    }

    return room_map.at(next_label).mundane_map.at_pos(next_pos);
}

struct cost_frame {
    advt::xy_pos<int64_t> pos;
    int64_t cost{};
};

int64_t calc_mundane_cost(const room &ro, const advt::xy_pos<int64_t> &in, const advt::xy_pos<int64_t> &out)
{
    auto mundane_map = ro.mundane_map;
    std::queue<cost_frame> cost_stack;
    cost_stack.emplace(in);
    mundane_map.at_pos(in) = '#';
    std::array<advt::xy_pos<int64_t>, 4> dirs{ advt::xy_pos<int64_t>::right(), advt::xy_pos<int64_t>::down(),
                                               advt::xy_pos<int64_t>::left(), advt::xy_pos<int64_t>::up() };

    auto dim = mundane_map.get_dim<int64_t>();

    while (!cost_stack.empty()) {
        auto frame = cost_stack.front();
        cost_stack.pop();

        for (auto &dir : dirs) {
            auto next_pos = frame.pos + dir;
            if (advt::is_pos_on_map(next_pos, dim) && mundane_map.at_pos(next_pos) == '.') {
                if (next_pos == out)
                    return frame.cost + 2;
                cost_stack.emplace(next_pos, frame.cost + 1);
                mundane_map.at_pos(next_pos) = '#';
            }
        }
    }

    return std::numeric_limits<int64_t>::max();
}

void calc_room_cost(const room &ro, std::unordered_map<room_cost_key, std::array<int64_t, 6>> &cost_map,
                    char room_label)
{
    auto dim = ro.mundane_map.get_dim<int64_t>();
    auto left = advt::xy_pos<int64_t>{ 0, dim.y / 2 };
    auto top = advt::xy_pos<int64_t>{ dim.y / 2, 0 };
    auto right = advt::xy_pos<int64_t>{ dim.x - 1, dim.y / 2 };
    auto bottom = advt::xy_pos<int64_t>{ dim.x / 2, dim.y - 1 };
    ADVT_ASSERT(!cost_map.contains({ room_label, 0 }), "Room cost already exists!");
    auto &costs = cost_map[{ room_label, 0 }];

    //3 costs left to top, right, and bottom
    costs.at(0) = calc_mundane_cost(ro, left, top);
    costs.at(1) = calc_mundane_cost(ro, left, right);
    costs.at(2) = calc_mundane_cost(ro, left, bottom);

    //2 costs top to bottom and right
    costs.at(3) = calc_mundane_cost(ro, top, bottom);
    costs.at(4) = calc_mundane_cost(ro, top, right);

    //1 cost bottom to right
    costs.at(5) = calc_mundane_cost(ro, bottom, right);
}

int64_t get_room_cost(const std::unordered_map<char, room> &room_map, const advt::xy_pos<int64_t> &p1,
                      const advt::xy_pos<int64_t> &dir,
                      const std::unordered_map<room_cost_key, std::array<int64_t, 6>> &cost_map, char room_label,
                      int recursion)
{
    bool left_right = (p1.x % 2) == 0;
    advt::xy_pos<int64_t> pos;
    int cost_index{};

    if (left_right) {
        if (dir == advt::xy_pos<int64_t>::right() + advt::xy_pos<int64_t>::up()) {
            pos = p1 / 2;
            cost_index = 0;
        } else if (dir == advt::xy_pos<int64_t>::right() + advt::xy_pos<int64_t>::right()) {
            pos = p1 / 2;
            cost_index = 1;
        } else if (dir == advt::xy_pos<int64_t>::right() + advt::xy_pos<int64_t>::down()) {
            pos = p1 / 2;
            cost_index = 2;
        } else if (dir == advt::xy_pos<int64_t>::left() + advt::xy_pos<int64_t>::up()) {
            pos = (p1 - 1) / 2;
            cost_index = 4;
        } else if (dir == advt::xy_pos<int64_t>::left() + advt::xy_pos<int64_t>::left()) {
            pos = (p1 - 1) / 2;
            cost_index = 1;
        } else if (dir == advt::xy_pos<int64_t>::left() + advt::xy_pos<int64_t>::down()) {
            pos = (p1 - 1) / 2;
            cost_index = 5;
        }
    } else {
        if (dir == advt::xy_pos<int64_t>::up() + advt::xy_pos<int64_t>::left()) {
            pos = (p1 - 1) / 2;
            cost_index = 2;
        } else if (dir == advt::xy_pos<int64_t>::up() + advt::xy_pos<int64_t>::up()) {
            pos = (p1 - 1) / 2;
            cost_index = 3;
        } else if (dir == advt::xy_pos<int64_t>::up() + advt::xy_pos<int64_t>::right()) {
            pos = (p1 - 1) / 2;
            cost_index = 5;
        } else if (dir == advt::xy_pos<int64_t>::down() + advt::xy_pos<int64_t>::left()) {
            pos = p1 / 2;
            cost_index = 0;
        } else if (dir == advt::xy_pos<int64_t>::down() + advt::xy_pos<int64_t>::down()) {
            pos = p1 / 2;
            cost_index = 3;
        } else if (dir == advt::xy_pos<int64_t>::down() + advt::xy_pos<int64_t>::right()) {
            pos = p1 / 2;
            cost_index = 4;
        }
    }
    char label = room_map.at(room_label).recursive_map.at_pos(pos);
    int64_t cost = cost_map.at({ label, recursion }).at(cost_index);
    return cost;
}

int64_t calc_recursive_cost(const std::unordered_map<char, room> &room_map,
                            std::unordered_map<room_cost_key, std::array<int64_t, 6>> &cost_map, char room_label,
                            const advt::xy_pos<int64_t> &in, const advt::xy_pos<int64_t> &out, int recursion)
{
    // clang-format off
    std::array<advt::xy_pos<int64_t>, 6> left_right_dirs{
        advt::xy_pos<int64_t>::right() + advt::xy_pos<int64_t>::up(),
        advt::xy_pos<int64_t>::right() + advt::xy_pos<int64_t>::right(),
        advt::xy_pos<int64_t>::right() + advt::xy_pos<int64_t>::down(),
        advt::xy_pos<int64_t>::left() + advt::xy_pos<int64_t>::up(),
        advt::xy_pos<int64_t>::left() + advt::xy_pos<int64_t>::left(),
        advt::xy_pos<int64_t>::left() + advt::xy_pos<int64_t>::down()
    };

    std::array<advt::xy_pos<int64_t>, 6> top_bottom_dirs{ 
        advt::xy_pos<int64_t>::up() + advt::xy_pos<int64_t>::left(),
        advt::xy_pos<int64_t>::up() + advt::xy_pos<int64_t>::up(),
        advt::xy_pos<int64_t>::up() + advt::xy_pos<int64_t>::right(),
        advt::xy_pos<int64_t>::down() + advt::xy_pos<int64_t>::left(),
        advt::xy_pos<int64_t>::down() + advt::xy_pos<int64_t>::down(),
        advt::xy_pos<int64_t>::down() + advt::xy_pos<int64_t>::right() 
    };
    // clang-format on

    //auto in = advt::xy_pos<int64_t>{ 0, 5 };
    //auto out = advt::xy_pos<int64_t>{ 10, 5 };
    auto dim = room_map.at(room_label).recursive_map.get_dim<int64_t>() * 2 + 1;

    std::unordered_map<advt::xy_pos<int64_t>, int64_t> local_cost_map;
    std::queue<advt::xy_pos<int64_t>> cost_stack;
    cost_stack.emplace(in);
    local_cost_map[in] = 0;

    while (!cost_stack.empty()) {
        auto pos = cost_stack.front();
        cost_stack.pop();
        //determine if point is left_right or top_bottom
        bool left_right = (pos.x % 2) == 0;
        auto &dirs = left_right ? left_right_dirs : top_bottom_dirs;

        for (const auto &dir : dirs) {
            auto next_pos = pos + dir;
            if (advt::is_pos_on_map(next_pos, dim)) {
                //get cost
                int64_t cost = get_room_cost(room_map, pos, dir, cost_map, room_label, recursion);
                if (cost == std::numeric_limits<int64_t>::max() || local_cost_map.contains(next_pos))
                    continue;

                if (next_pos == out)
                    return cost + local_cost_map.at(pos);
                local_cost_map[next_pos] = cost + local_cost_map.at(pos);

                cost_stack.emplace(next_pos);
            }
        }
    }
    return std::numeric_limits<int64_t>::max();
}

void calc_recursive_room_cost(const std::unordered_map<char, room> &room_map,
                              std::unordered_map<room_cost_key, std::array<int64_t, 6>> &cost_map, char room_label,
                              int recursion)
{
    auto dim = room_map.at(room_label).recursive_map.get_dim<int64_t>();
    auto left = advt::xy_pos<int64_t>{ 0, dim.y };
    auto top = advt::xy_pos<int64_t>{ dim.x, 0 };
    auto right = advt::xy_pos<int64_t>{ dim.x * 2, dim.y };
    auto bottom = advt::xy_pos<int64_t>{ dim.x, dim.y * 2 };
    ADVT_ASSERT(!cost_map.contains({ room_label, recursion }), "Room cost already exists!");
    auto &costs = cost_map[{ room_label, recursion }];

    //3 costs left to top, right, and bottom
    costs.at(0) = calc_recursive_cost(room_map, cost_map, room_label, left, top, recursion - 1);
    costs.at(1) = calc_recursive_cost(room_map, cost_map, room_label, left, right, recursion - 1);
    costs.at(2) = calc_recursive_cost(room_map, cost_map, room_label, left, bottom, recursion - 1);

    //2 costs top to bottom and right
    costs.at(3) = calc_recursive_cost(room_map, cost_map, room_label, top, bottom, recursion - 1);
    costs.at(4) = calc_recursive_cost(room_map, cost_map, room_label, top, right, recursion - 1);

    //1 cost bottom to right
    costs.at(5) = calc_recursive_cost(room_map, cost_map, room_label, bottom, right, recursion - 1);
}

void solve_day(advt::file_reader &reader)
{
    std::unordered_map<char, room> room_defs;
    for (str_line_t line; reader.read_line(line);) {
        std::vector<std::string_view> views;
        bool is_all_parsed{};
        bool is_not_at_end{};
        char room_label{};
        room read_room;

        //room label
        is_all_parsed = advt::get_token_list(line, views, "\"", true);
        ADVT_ASSERT(is_all_parsed, "Did not parse all of string");
        room_label = views.at(1).at(0);
        reader.read_line(line);

        //recursive map
        while (true) {
            reader.read_line(line);
            if (line.empty())
                break;

            read_room.recursive_map.emplace_back();
            for (auto c : line)
                read_room.recursive_map.back().push_back(c);
        }

        //mundane map
        while (true) {
            is_not_at_end = reader.read_line(line);
            if (line.empty())
                break;

            read_room.mundane_map.emplace_back();
            for (auto c : line)
                read_room.mundane_map.back().push_back(c);
        }

        room_defs[room_label] = read_room;

        if (!is_not_at_end)
            break;

        reader.read_line(line);
    }

    std::unordered_map<room_cost_key, std::array<int64_t, 6>> cost_map;

    for (const auto &room : room_defs) {
        calc_room_cost(room.second, cost_map, room.first);
    }

    for (int i = 1; i < 9; ++i) {
        for (const auto &room : room_defs) {
            calc_recursive_room_cost(room_defs, cost_map, room.first, i);
        }
    }

    auto dim = room_defs.at('T').recursive_map.get_dim<int64_t>();
    auto part1_result = calc_recursive_cost(room_defs, cost_map, 'T', { 0, dim.y }, { dim.x * 2, dim.y }, 8) - 1;

    // int recursions = 1;
    // char start_label = 'T';

    // auto [original_dim, dim] = calc_dim(room_defs.at(start_label), recursions);

    // for (int64_t y = 0; y < 30; ++y) {
    //     for (int64_t x = 0; x < 30; ++x) {
    //         auto c = at_pos(room_defs, { x, y }, original_dim, dim, recursions, start_label);
    //         atl::print("{}", c);
    //     }
    //     atl::println();
    // }

    atl::println("Day 12:");
    atl::println("{}", part1_result);
}

}
