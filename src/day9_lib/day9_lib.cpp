
#include "day9_lib/day9_lib.hpp"
#include "day_types/day9_types.hpp"
#include "advent_lib/advent_lib.hpp"
#include "advent_port/advent_port.hpp"

namespace day9
{

bool is_not_connected_to(const advt::xy_map<std::vector<std::vector<char>>> &circuit_map, const advt::xy_pos &pos,
                         const advt::xy_pos &dir)
{
    auto dim = advt::xy_pos{ circuit_map.front().size(), circuit_map.size() };
    if (!advt::is_pos_on_map(pos + dir, dim))
        return true;

    char c = circuit_map.at_pos(pos + dir);

    if (dir == advt::xy_right) {
        if (c == '#' || c == 'F' || c == 'L' || c == '|')
            return true;
    } else if (dir == advt::xy_down) {
        if (c == '#' || c == 'F' || c == '7' || c == '-')
            return true;
    } else if (dir == advt::xy_left) {
        if (c == '#' || c == '7' || c == 'J' || c == '|')
            return true;
    } else if (dir == advt::xy_up) {
        if (c == '#' || c == 'L' || c == 'J' || c == '-')
            return true;
    } else {
        ADVT_ASSERT(false, "Bad direction parameter!");
    }
    //this includes '.' so this means may be possible
    return false;
}

bool is_connected_to(const advt::xy_map<std::vector<std::vector<char>>> &circuit_map, const advt::xy_pos &pos,
                     const advt::xy_pos &dir)
{
    auto dim = advt::xy_pos{ circuit_map.front().size(), circuit_map.size() };
    if (!advt::is_pos_on_map(pos + dir, dim))
        return false;

    char c = circuit_map.at_pos(pos + dir);
    if (c == '#')
        return false;

    if (dir == advt::xy_right) {
        if (c == '7' || c == 'J' || c == '-')
            return true;
    } else if (dir == advt::xy_down) {
        if (c == 'L' || c == 'J' || c == '|')
            return true;
    } else if (dir == advt::xy_left) {
        if (c == 'F' || c == 'L' || c == '-')
            return true;
    } else if (dir == advt::xy_up) {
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
    auto dim = advt::xy_pos{ circuit_map.front().size(), circuit_map.size() };
    bool any_found{};

    //check corners
    for (int y = 0; y < dim.y; ++y) {
        for (int x = 0; x < dim.x; ++x) {
            if (circuit_map.at(y).at(x) != '.')
                continue;

            bool is_not_right = is_not_connected_to(circuit_map, advt::xy_pos{ x, y }, advt::xy_right);
            bool is_not_down = is_not_connected_to(circuit_map, advt::xy_pos{ x, y }, advt::xy_down);
            bool is_not_left = is_not_connected_to(circuit_map, advt::xy_pos{ x, y }, advt::xy_left);
            bool is_not_up = is_not_connected_to(circuit_map, advt::xy_pos{ x, y }, advt::xy_up);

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
    auto dim = advt::xy_pos{ circuit_map.front().size(), circuit_map.size() };
    bool any_found{};

    for (int y = 0; y < dim.y; ++y) {
        for (int x = 0; x < dim.x; ++x) {
            if (circuit_map.at(y).at(x) != '.')
                continue;

            bool is_right = is_connected_to(circuit_map, advt::xy_pos{ x, y }, advt::xy_right);
            bool is_down = is_connected_to(circuit_map, advt::xy_pos{ x, y }, advt::xy_down);
            bool is_left = is_connected_to(circuit_map, advt::xy_pos{ x, y }, advt::xy_left);
            bool is_up = is_connected_to(circuit_map, advt::xy_pos{ x, y }, advt::xy_up);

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
    for (auto &row : circuit_map) {
        for (auto c : row) {
            atl::print("{}", c);
        }
        atl::println();
    }
    atl::println();
}

int64_t calc_print_time(char c, const advt::xy_pos &pos)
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
    auto dim = advt::xy_pos{ circuit_map.front().size(), circuit_map.size() };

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
            auto pos = advt::xy_pos{ x, y };
            part1_result += calc_print_time(circuit_map.at_pos(pos), pos);
        }
    }

    atl::println("Day 9:");
    atl::println("{}", part1_result);
}

}