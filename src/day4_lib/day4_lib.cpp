
#include "day4_lib/day4_lib.hpp"
#include "day_types/day4_types.hpp"
#include "advent_lib/advent_lib.hpp"
#include "advent_port/advent_port.hpp"

namespace day4
{

bool compare_substr(const list_views_t &views)
{
    for (size_t i = 0; i < views.front().length(); ++i) {
        char known_char{ '?' };
        for (auto view : views) {
            if (i >= view.size())
                break;
            if (known_char == '?' && view.at(i) != '?')
                known_char = view.at(i);
            if (!(known_char == view.at(i) || view.at(i) == '?'))
                return false;
        }
    }

    return true;
}

size_t part1_determine_shortest_sequence(const str_line_t &barcode)
{
    for (size_t length = 1; length < barcode.length(); ++length) {
        list_views_t views;
        views.push_back(str_view_t(barcode).substr(0, length));
        for (size_t i = length; i < barcode.length(); i += length) {
            views.push_back(str_view_t(barcode).substr(i, length));
        }
        if (compare_substr(views))
            return length;
    }
    return barcode.length();
}

void solve_day(advt::file_reader &reader)
{
    size_t part1_result{ 0 };
    str_line_t part2_str;

    for (str_line_t line; reader.read_line(line);) {
        part1_result += part1_determine_shortest_sequence(line);
        part2_str.append(line);
    }

    size_t part2_result = part1_determine_shortest_sequence(part2_str);

    atl::println("Day 4:");
    atl::println("{}", part1_result);
    atl::println("{}", part2_result);
}

}