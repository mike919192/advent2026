
#include "day9_lib/day9_lib.hpp"
#include "day_types/day9_types.hpp"
#include "advent_lib/advent_lib.hpp"
#include "advent_port/advent_port.hpp"

namespace day9
{

using xy_pos = advt::xy_pos<int>;

bool is_not_connected_to(const advt::xy_map<std::vector<std::vector<char>>> &circuit_map, const xy_pos &pos,
                         const xy_pos &dir)
{
    auto dim = xy_pos{ circuit_map.front().size(), circuit_map.size() };
    if (!advt::is_pos_on_map(pos + dir, dim))
        return true;

    char c = circuit_map.at_pos(pos + dir);

    if (dir == xy_pos::right()) {
        if (c == '#' || c == 'F' || c == 'L' || c == '|')
            return true;
    } else if (dir == xy_pos::down()) {
        if (c == '#' || c == 'F' || c == '7' || c == '-')
            return true;
    } else if (dir == xy_pos::left()) {
        if (c == '#' || c == '7' || c == 'J' || c == '|')
            return true;
    } else if (dir == xy_pos::up()) {
        if (c == '#' || c == 'L' || c == 'J' || c == '-')
            return true;
    } else {
        ADVT_ASSERT(false, "Bad direction parameter!");
    }
    //this includes '.' so this means may be possible
    return false;
}

bool is_connected_to(const advt::xy_map<std::vector<std::vector<char>>> &circuit_map, const xy_pos &pos,
                     const xy_pos &dir)
{
    auto dim = xy_pos{ circuit_map.front().size(), circuit_map.size() };
    if (!advt::is_pos_on_map(pos + dir, dim))
        return false;

    char c = circuit_map.at_pos(pos + dir);
    if (c == '#')
        return false;

    if (dir == xy_pos::right()) {
        if (c == '7' || c == 'J' || c == '-')
            return true;
    } else if (dir == xy_pos::down()) {
        if (c == 'L' || c == 'J' || c == '|')
            return true;
    } else if (dir == xy_pos::left()) {
        if (c == 'F' || c == 'L' || c == '-')
            return true;
    } else if (dir == xy_pos::up()) {
        if (c == 'F' || c == '7' || c == '|')
            return true;
    } else {
        ADVT_ASSERT(false, "Bad direction parameter!");
    }
    //this includes '.' so this means may be possible
    return false;
}

bool find_corners(advt::xy_map<std::vector<std::vector<char>>> &circuit_map)
{
    auto dim = xy_pos{ circuit_map.front().size(), circuit_map.size() };
    bool any_found{};

    //check corners
    for (int y = 0; y < dim.y; ++y) {
        for (int x = 0; x < dim.x; ++x) {
            if (circuit_map.at(y).at(x) != '.')
                continue;

            bool is_not_right = is_not_connected_to(circuit_map, xy_pos{ x, y }, xy_pos::right());
            bool is_not_down = is_not_connected_to(circuit_map, xy_pos{ x, y }, xy_pos::down());
            bool is_not_left = is_not_connected_to(circuit_map, xy_pos{ x, y }, xy_pos::left());
            bool is_not_up = is_not_connected_to(circuit_map, xy_pos{ x, y }, xy_pos::up());

            //top left
            if (!is_not_right && !is_not_down && is_not_left && is_not_up) {
                circuit_map.at(y).at(x) = 'F';
                any_found |= true;
                continue;
            }

            //top right
            if (is_not_right && !is_not_down && !is_not_left && is_not_up) {
                circuit_map.at(y).at(x) = '7';
                any_found |= true;
                continue;
            }

            //bottom left
            if (!is_not_right && is_not_down && is_not_left && !is_not_up) {
                circuit_map.at(y).at(x) = 'L';
                any_found |= true;
                continue;
            }

            //bottom right
            if (is_not_right && is_not_down && !is_not_left && !is_not_up) {
                circuit_map.at(y).at(x) = 'J';
                any_found |= true;
                continue;
            }

            //vertical
            if (is_not_right && !is_not_down && is_not_left && !is_not_up) {
                circuit_map.at(y).at(x) = '|';
                any_found |= true;
                continue;
            }

            //horizontal
            if (!is_not_right && is_not_down && !is_not_left && is_not_up) {
                circuit_map.at(y).at(x) = '-';
                any_found |= true;
                continue;
            }
        }
    }
    return any_found;
}

bool find_connections(advt::xy_map<std::vector<std::vector<char>>> &circuit_map)
{
    auto dim = xy_pos{ circuit_map.front().size(), circuit_map.size() };
    bool any_found{};

    for (int y = 0; y < dim.y; ++y) {
        for (int x = 0; x < dim.x; ++x) {
            if (circuit_map.at(y).at(x) != '.')
                continue;

            bool is_right = is_connected_to(circuit_map, xy_pos{ x, y }, xy_pos::right());
            bool is_down = is_connected_to(circuit_map, xy_pos{ x, y }, xy_pos::down());
            bool is_left = is_connected_to(circuit_map, xy_pos{ x, y }, xy_pos::left());
            bool is_up = is_connected_to(circuit_map, xy_pos{ x, y }, xy_pos::up());

            //horizontal
            if (is_right && is_left) {
                circuit_map.at(y).at(x) = '-';
                any_found |= true;
                continue;
            }

            //vertical
            if (is_down && is_up) {
                circuit_map.at(y).at(x) = '|';
                any_found |= true;
                continue;
            }

            //down right
            if (is_down && is_right) {
                circuit_map.at(y).at(x) = 'F';
                any_found |= true;
                continue;
            }

            //down left
            if (is_down && is_left) {
                circuit_map.at(y).at(x) = '7';
                any_found |= true;
                continue;
            }

            //up right
            if (is_up && is_right) {
                circuit_map.at(y).at(x) = 'L';
                any_found |= true;
                continue;
            }

            //up left
            if (is_up && is_left) {
                circuit_map.at(y).at(x) = 'J';
                any_found |= true;
                continue;
            }
        }
    }
    return any_found;
}

void print_circuit_map(const advt::xy_map<std::vector<std::vector<char>>> &circuit_map)
{
    // for (auto &row : circuit_map) {
    //     for (auto c : row) {
    //         atl::print("{}", c);
    //     }
    //     atl::println();
    // }
    // atl::println();
}

int64_t calc_print_time(char c, const xy_pos &pos)
{
    int value{};
    switch (c) {
    case '|':
        value = 2;
        break;
    case '-':
        value = 3;
        break;
    case 'F':
        value = 5;
        break;
    case '7':
        value = 7;
        break;
    case 'L':
        value = 11;
        break;
    case 'J':
        value = 13;
        break;

    default:
        break;
    }

    return value * (1 + pos.x * 1000 + pos.y);
}

bool part2_check_unreachable(advt::xy_map<std::vector<std::vector<char>>> circuit_map)
{
    std::vector<xy_pos> to_process;
    to_process.push_back(xy_pos{ 0, 0 });

    while (!to_process.empty()) {
        auto pos = to_process.back();
        to_process.pop_back();

        bool is_not_right = is_not_connected_to(circuit_map, pos, xy_pos::right());
        bool is_not_down = is_not_connected_to(circuit_map, pos, xy_pos::down());
        bool is_not_left = is_not_connected_to(circuit_map, pos, xy_pos::left());
        bool is_not_up = is_not_connected_to(circuit_map, pos, xy_pos::up());

        if (circuit_map.at_pos(pos) == '.') {
            if (!is_not_right)
                to_process.push_back(pos + xy_pos::right());
            if (!is_not_down)
                to_process.push_back(pos + xy_pos::down());
            if (!is_not_left)
                to_process.push_back(pos + xy_pos::left());
            if (!is_not_up)
                to_process.push_back(pos + xy_pos::up());
            circuit_map.at_pos(pos) = '#';
            print_circuit_map(circuit_map);
        } else if (circuit_map.at_pos(pos) == '|') {
            if (!is_not_up)
                to_process.push_back(pos + xy_pos::up());
            if (!is_not_down)
                to_process.push_back(pos + xy_pos::down());
            circuit_map.at_pos(pos) = '#';
            print_circuit_map(circuit_map);
        } else if (circuit_map.at_pos(pos) == '-') {
            if (!is_not_left)
                to_process.push_back(pos + xy_pos::left());
            if (!is_not_right)
                to_process.push_back(pos + xy_pos::right());
            circuit_map.at_pos(pos) = '#';
            print_circuit_map(circuit_map);
        } else if (circuit_map.at_pos(pos) == 'F') {
            if (!is_not_right)
                to_process.push_back(pos + xy_pos::right());
            if (!is_not_down)
                to_process.push_back(pos + xy_pos::down());
            circuit_map.at_pos(pos) = '#';
            print_circuit_map(circuit_map);
        } else if (circuit_map.at_pos(pos) == '7') {
            if (!is_not_left)
                to_process.push_back(pos + xy_pos::left());
            if (!is_not_down)
                to_process.push_back(pos + xy_pos::down());
            circuit_map.at_pos(pos) = '#';
            print_circuit_map(circuit_map);
        } else if (circuit_map.at_pos(pos) == 'L') {
            if (!is_not_up)
                to_process.push_back(pos + xy_pos::up());
            if (!is_not_right)
                to_process.push_back(pos + xy_pos::right());
            circuit_map.at_pos(pos) = '#';
            print_circuit_map(circuit_map);
        } else if (circuit_map.at_pos(pos) == 'J') {
            if (!is_not_up)
                to_process.push_back(pos + xy_pos::up());
            if (!is_not_left)
                to_process.push_back(pos + xy_pos::left());
            circuit_map.at_pos(pos) = '#';
            print_circuit_map(circuit_map);
        }
    }
    bool filled = std::ranges::all_of(circuit_map, [](auto &row) {
        return std::ranges::all_of(row, [](auto c) { return c != '.'; });
    });
    return filled;
}

bool part2_find_circuit(const advt::xy_map<std::vector<std::vector<char>>> &original_map,
                        advt::xy_map<std::vector<std::vector<char>>> &circuit_map, const xy_pos &pos, const xy_pos &dir,
                        int depth)
{
    if (!part2_check_unreachable(circuit_map)) {
        atl::println("{}", depth);
        return false;
    }

    if (depth > 0 && pos == xy_pos{ 0, 0 } && dir == xy_pos::up()) {
        //did we actually fill the circuit?
        bool filled = std::ranges::all_of(circuit_map, [](auto &row) {
            return std::ranges::all_of(row, [](auto c) { return c != '.'; });
        });
        atl::println("{}", depth);
        return filled;
    }

    bool is_not_right = is_not_connected_to(circuit_map, pos, xy_pos::right());
    bool is_not_down = is_not_connected_to(circuit_map, pos, xy_pos::down());
    bool is_not_left = is_not_connected_to(circuit_map, pos, xy_pos::left());
    bool is_not_up = is_not_connected_to(circuit_map, pos, xy_pos::up());

    bool is_right = is_connected_to(circuit_map, pos, xy_pos::right());
    bool is_down = is_connected_to(circuit_map, pos, xy_pos::down());
    bool is_left = is_connected_to(circuit_map, pos, xy_pos::left());
    bool is_up = is_connected_to(circuit_map, pos, xy_pos::up());

    // '|'
    if ((original_map.at_pos(pos) == '|' || original_map.at_pos(pos) == '.') && (!is_left || is_not_left) &&
        (!is_right || is_not_right) && (is_up || !is_not_up) && (is_down || !is_not_down)) {
        circuit_map.at_pos(pos) = '|';
        xy_pos next_dir;
        if (dir == xy_pos::down())
            next_dir = xy_pos::down();
        else
            next_dir = xy_pos::up();
        print_circuit_map(circuit_map);
        if (!part2_find_circuit(original_map, circuit_map, pos + next_dir, next_dir, depth + 1)) {
            if (original_map.at_pos(pos) == '.')
                circuit_map.at_pos(pos) = '.';
            print_circuit_map(circuit_map);
        } else {
            return true;
        }
    }

    // '-'
    if ((original_map.at_pos(pos) == '-' || original_map.at_pos(pos) == '.') && (is_left || !is_not_left) &&
        (is_right || !is_not_right) && (!is_up || is_not_up) && (!is_down || is_not_down)) {
        circuit_map.at_pos(pos) = '-';
        xy_pos next_dir;
        if (dir == xy_pos::right())
            next_dir = xy_pos::right();
        else
            next_dir = xy_pos::left();
        print_circuit_map(circuit_map);
        if (!part2_find_circuit(original_map, circuit_map, pos + next_dir, next_dir, depth + 1)) {
            if (original_map.at_pos(pos) == '.')
                circuit_map.at_pos(pos) = '.';
            print_circuit_map(circuit_map);
        } else {
            return true;
        }
    }

    // 'F'
    if ((original_map.at_pos(pos) == 'F' || original_map.at_pos(pos) == '.') && (!is_left || is_not_left) &&
        (is_right || !is_not_right) && (!is_up || is_not_up) && (is_down || !is_not_down)) {
        circuit_map.at_pos(pos) = 'F';
        xy_pos next_dir;
        if (dir == xy_pos::up())
            next_dir = xy_pos::right();
        else
            next_dir = xy_pos::down();
        print_circuit_map(circuit_map);
        if (!part2_find_circuit(original_map, circuit_map, pos + next_dir, next_dir, depth + 1)) {
            if (original_map.at_pos(pos) == '.')
                circuit_map.at_pos(pos) = '.';
            print_circuit_map(circuit_map);
        } else {
            return true;
        }
    }

    // '7'
    if ((original_map.at_pos(pos) == '7' || original_map.at_pos(pos) == '.') && (is_left || !is_not_left) &&
        (!is_right || is_not_right) && (!is_up || is_not_up) && (is_down || !is_not_down)) {
        circuit_map.at_pos(pos) = '7';
        xy_pos next_dir;
        if (dir == xy_pos::up())
            next_dir = xy_pos::left();
        else
            next_dir = xy_pos::down();
        print_circuit_map(circuit_map);
        if (!part2_find_circuit(original_map, circuit_map, pos + next_dir, next_dir, depth + 1)) {
            if (original_map.at_pos(pos) == '.')
                circuit_map.at_pos(pos) = '.';
            print_circuit_map(circuit_map);
        } else {
            return true;
        }
    }

    // 'L'
    if ((original_map.at_pos(pos) == 'L' || original_map.at_pos(pos) == '.') && (!is_left || is_not_left) &&
        (is_right || !is_not_right) && (is_up || !is_not_up) && (!is_down || is_not_down)) {
        circuit_map.at_pos(pos) = 'L';
        xy_pos next_dir;
        if (dir == xy_pos::down())
            next_dir = xy_pos::right();
        else
            next_dir = xy_pos::up();
        print_circuit_map(circuit_map);
        if (!part2_find_circuit(original_map, circuit_map, pos + next_dir, next_dir, depth + 1)) {
            if (original_map.at_pos(pos) == '.')
                circuit_map.at_pos(pos) = '.';
            print_circuit_map(circuit_map);
        } else {
            return true;
        }
    }

    // 'J'
    if ((original_map.at_pos(pos) == 'J' || original_map.at_pos(pos) == '.') && (is_left || !is_not_left) &&
        (!is_right || is_not_right) && (is_up || !is_not_up) && (!is_down || is_not_down)) {
        circuit_map.at_pos(pos) = 'J';
        xy_pos next_dir;
        if (dir == xy_pos::down())
            next_dir = xy_pos::left();
        else
            next_dir = xy_pos::up();
        print_circuit_map(circuit_map);
        if (!part2_find_circuit(original_map, circuit_map, pos + next_dir, next_dir, depth + 1)) {
            if (original_map.at_pos(pos) == '.')
                circuit_map.at_pos(pos) = '.';
            print_circuit_map(circuit_map);
        } else {
            return true;
        }
    }

    return false;
}

void solve_day(advt::file_reader &reader)
{
    advt::xy_map<std::vector<std::vector<char>>> circuit_map;
    circuit_map.emplace_back();

    for (char c; reader.read_char(c);) {
        if (c != '\n')
            circuit_map.back().push_back(c);
        else
            circuit_map.emplace_back();
    }
    circuit_map.pop_back();
    auto dim = xy_pos{ circuit_map.front().size(), circuit_map.size() };

    bool any_found{};

    do {
        any_found = false;

        any_found |= find_corners(circuit_map);

        print_circuit_map(circuit_map);

        any_found |= find_connections(circuit_map);

        print_circuit_map(circuit_map);

    } while (any_found);

    int64_t part1_result{};
    for (int y = 0; y < dim.y; ++y) {
        for (int x = 0; x < dim.x; ++x) {
            auto pos = xy_pos{ x, y };
            part1_result += calc_print_time(circuit_map.at_pos(pos), pos);
        }
    }

    auto working_map = circuit_map;

    part2_find_circuit(circuit_map, working_map, xy_pos{ 0, 0 }, xy_pos::up(), 0);

    int64_t part2_result{};
    for (int y = 0; y < dim.y; ++y) {
        for (int x = 0; x < dim.x; ++x) {
            auto pos = xy_pos{ x, y };
            part2_result += calc_print_time(working_map.at_pos(pos), pos);
        }
    }

    atl::println("Day 9:");
    atl::println("{}", part1_result);
    atl::println("{}", part2_result);
}

}