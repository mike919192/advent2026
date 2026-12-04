
#include "day3_lib/day3_lib.hpp"
#include "day_types/day3_types.hpp"
#include "advent_lib/advent_lib.hpp"
#include "advent_port/advent_port.hpp"
#include <cstddef>
#include <cstdint>

namespace day3
{

using tree_xy_map_t = advt::xy_map<tree_map_t>;

int part1_count_rectangles(tree_xy_map_t &tree_map)
{
    auto dim = advt::xy_pos{ tree_map.front().size(), tree_map.size() };
    int count{ 0 };

    for (int y = 0; y < dim.y - 1; ++y) {
        for (int x = 0; x < dim.x - 1; ++x) {
            auto top_left = advt::xy_pos{ x, y };

            //if top left is not on a tree we can skip
            if (tree_map.at_pos(top_left) != '#')
                continue;

            for (auto bottom_right = top_left + advt::xy_pos{ 1, 1 }; advt::is_pos_on_map(bottom_right, dim);
                 bottom_right += advt::xy_pos{ 1, 1 }) {
                auto top_right = advt::xy_pos{ bottom_right.x, top_left.y };
                auto bottom_left = advt::xy_pos{ top_left.x, bottom_right.y };

                if ((tree_map.at_pos(top_left) == '#') && (tree_map.at_pos(bottom_right) == '#') &&
                    (tree_map.at_pos(top_right) == '#') && (tree_map.at_pos(bottom_left) == '#'))
                    ++count;
            }
        }
    }

    return count;
}

int part2_count_rectangles(tree_xy_map_t &tree_map)
{
    auto dim = advt::xy_pos{ tree_map.front().size(), tree_map.size() };
    int count{ 0 };

    for (int y = 0; y < dim.y - 1; ++y) {
        for (int x = 0; x < dim.x - 1; ++x) {
            auto top_left = advt::xy_pos{ x, y };

            //if top left is not on a tree we can skip
            if (tree_map.at_pos(top_left) != '#')
                continue;

            auto top_right = top_left + advt::xy_right;
            while (top_right.y < dim.y) {
                auto top_diff = top_right - top_left;
                auto side_diff = advt::xy_pos{ -top_diff.y, top_diff.x };
                auto bottom_left = top_left + side_diff;
                auto bottom_right = top_right + side_diff;

                if (advt::is_pos_on_map(bottom_left, dim) && advt::is_pos_on_map(bottom_right, dim) &&
                    (tree_map.at_pos(top_left) == '#') && (tree_map.at_pos(bottom_right) == '#') &&
                    (tree_map.at_pos(top_right) == '#') && (tree_map.at_pos(bottom_left) == '#'))
                    ++count;

                //scan top_right point
                top_right += advt::xy_right;
                //reached the right edge
                if (!advt::is_pos_on_map(top_right, dim))
                    top_right = advt::xy_pos{ top_left.x + 1, top_right.y + 1 };
            }
        }
    }

    return count;
}

void solve_day(advt::file_reader &reader)
{
    tree_xy_map_t tree_map;
    for (str_line_t line; reader.read_line(line);) {
        //tree_map.insert(line.begin())
        tree_map.emplace_back();
        tree_map.back().insert(tree_map.back().begin(), line.begin(), line.end());
    }

    auto part1_result = part1_count_rectangles(tree_map);
    auto part2_result = part2_count_rectangles(tree_map);

    atl::println("Day 3:");
    atl::println("{}", part1_result);
    atl::println("{}", part2_result);
}

}