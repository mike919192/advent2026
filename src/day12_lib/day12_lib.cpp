
#include "day12_lib/day12_lib.hpp"
#include "day_types/day12_types.hpp"
#include "advent_lib/advent_lib.hpp"
#include "advent_port/advent_port.hpp"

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

    int recursions = 1;
    char start_label = 'T';

    auto [original_dim, dim] = calc_dim(room_defs.at(start_label), recursions);

    for (int64_t y = 0; y < 30; ++y) {
        for (int64_t x = 0; x < 30; ++x) {
            auto c = at_pos(room_defs, { x, y }, original_dim, dim, recursions, start_label);
            atl::print("{}", c);
        }
        atl::println();
    }

    //atl::println("Day 12:");
}

}
