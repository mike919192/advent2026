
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
        lights[(*itr).first] = (*itr).second;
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

        //remove layer
        remove_lights(corner_lights, light_map);
        remove_lights(edge_lights, light_map);
    }

    atl::println("Day 6:");
    atl::println("{}", (*light_map.begin()).first);
    //atl::println("{}", part2_result);
}

}