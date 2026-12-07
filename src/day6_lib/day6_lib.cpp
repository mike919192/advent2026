
#include "day6_lib/day6_lib.hpp"
#include "day_types/day6_types.hpp"
#include "advent_lib/advent_lib.hpp"
#include "advent_port/advent_port.hpp"
#include <cstddef>
#include <cstdint>

namespace day6
{

void read_file(advt::file_reader &reader, light_map_t &light_map)
{
    for (str_line_t line; reader.read_line(line);) {
        lines_views_t views;
        bool is_all_parsed = advt::get_token_list(line, views, "-,", true);
        ADVT_ASSERT(is_all_parsed, "Did not parse all of string");
        auto left_value = advt::to_arithmetic<int>(views.at(0));
        if (!light_map.contains(left_value))
            light_map[left_value] = {};
        for (size_t i = 1; i < views.size(); ++i) {
            //add the link left to right
            auto right_value = advt::to_arithmetic<int>(views.at(i));
            auto &left_ref = light_map.at(left_value);
            auto left_itr = atl::find(left_ref.begin(), left_ref.end(), right_value);
            if (left_itr == left_ref.end())
                left_ref.push_back(right_value);

            //also fill in the reverse
            if (!light_map.contains(right_value))
                light_map[right_value] = {};
            auto &right_ref = light_map.at(right_value);
            auto right_itr = atl::find(right_ref.begin(), right_ref.end(), left_value);
            if (right_itr == right_ref.end())
                right_ref.push_back(left_value);
        }
    }
}

void find_points_with_n_connections(const light_map_t &light_map, light_map_t &lights, size_t n)
{
    auto itr = std::find_if(light_map.begin(), light_map.end(), [n](auto &a) { return a.second.size() == n; });
    while (itr != light_map.end()) {
        lights[itr->first] = itr->second;
        itr = std::find_if(++itr, light_map.end(), [n](auto &a) { return a.second.size() == n; });
    }
}

void remove_lights(const light_map_t &lights, light_map_t &light_map)
{
    //remove all reference in the original map
    for (auto &new_light : lights) {
        light_map.erase(new_light.first);
        for (auto &old_light : light_map) {
            auto itr = std::find(old_light.second.begin(), old_light.second.end(), new_light.first);
            if (itr != old_light.second.end())
                old_light.second.erase(itr);
        }
    }
}

auto find_point_with_right_value(light_map_t &map, int value)
{
    return std::find_if(map.begin(), map.end(), [value](auto &a) {
        return std::any_of(a.second.begin(), a.second.end(), [value](auto a) { return a == value; });
    });
}

void trace_edge(light_map_t &corners, light_map_t &edges, advt::xy_map<std::vector<std::vector<int>>> &light_xy_map)
{
    //pick corner one
    auto edge1 = corners.begin()->first;
    corners.erase(edge1);
    advt::xy_pos pos;
    advt::xy_pos dir = advt::xy_right;
    light_xy_map.at_pos(pos) = edge1;
    pos += dir;

    while (true) {
        while (true) {
            auto edge2 = find_point_with_right_value(edges, edge1);

            if (edge2 != edges.end()) {
                edge1 = edge2->first;
                edges.erase(edge1);
                light_xy_map.at_pos(pos) = edge1;
                pos += dir;
            } else {
                break;
            }
        }

        auto corner2 = find_point_with_right_value(corners, edge1);

        if (corner2 != corners.end()) {
            edge1 = corner2->first;
            corners.erase(edge1);
            light_xy_map.at_pos(pos) = edge1;
            if (dir == advt::xy_right)
                dir = advt::xy_down;
            else if (dir == advt::xy_down)
                dir = advt::xy_left;
            else if (dir == advt::xy_left)
                dir = advt::xy_up;
            else
                ADVT_ASSERT(false, "Should never get here!");
            pos += dir;
        } else {
            return;
        }
    }
}

void solve_day(advt::file_reader &reader)
{
    light_map_t light_map;
    read_file(reader, light_map);

    while (light_map.size() > 1) {
        //find corner lights
        light_map_t corner_lights;
        find_points_with_n_connections(light_map, corner_lights, 2);

        //find edge lights
        light_map_t edge_lights;
        find_points_with_n_connections(light_map, edge_lights, 3);

        advt::xy_map<std::vector<std::vector<int>>> light_xy_map;
        light_xy_map.resize(41);
        for (auto &map : light_xy_map)
            map.resize(41);
        trace_edge(corner_lights, edge_lights, light_xy_map);

        //remove layer
        remove_lights(corner_lights, light_map);
        remove_lights(edge_lights, light_map);

        auto itr = find_point_with_right_value(light_map, light_xy_map.at_pos({ 1, 0 }));
        ADVT_ASSERT(itr != light_map.end(), "Error finding next corner");
        auto start_corner = itr->first;

        auto itr2 = find_point_with_right_value(light_map, light_xy_map.at_pos({ 2, 0 }));
        ADVT_ASSERT(itr2 != light_map.end(), "Error finding next corner");
        auto start_edge = itr2->first;
    }

    atl::println("Day 6:");
    atl::println("{}", light_map.begin()->first);
    //atl::println("{}", part2_result);
}

}