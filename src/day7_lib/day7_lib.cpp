
#include "day7_lib/day7_lib.hpp"
#include "day_types/day7_types.hpp"
#include "advent_lib/advent_lib.hpp"
#include "advent_port/advent_port.hpp"

namespace day7
{

struct from_location_instruction {
    str_line_t label;
    advt::xy_pos offset;
    str_line_t ref_label;

    bool try_calc_position(location_map_t &locations) const
    {
        if (locations.contains(ref_label)) {
            advt::xy_pos ref_pos = locations.at(ref_label);
            locations[label] = ref_pos + offset;
            return true;
        }
        return false;
    }
};

struct between_location_instruction {
    str_line_t label;
    str_line_t ref_label1;
    str_line_t ref_label2;

    bool try_calc_position(location_map_t &locations) const
    {
        if (locations.contains(ref_label1) && locations.contains(ref_label2)) {
            advt::xy_pos ref_pos1 = locations.at(ref_label1);
            advt::xy_pos ref_pos2 = locations.at(ref_label2);
            locations[label] = advt::xy_pos{ (ref_pos1.x + ref_pos2.x) / 2, (ref_pos1.y + ref_pos2.y) / 2 };
            return true;
        }
        return false;
    }
};

using instruction_variant = atl::variant<from_location_instruction, between_location_instruction>;

struct instruction_dispatcher {
    static bool try_calc_position(const instruction_variant &instruction, location_map_t &locations)
    {
        return atl::visit([&locations](auto &&arg) -> bool { return arg.try_calc_position(locations); }, instruction);
    }
};

atl::string_view trim_plus(atl::string_view view)
{
    if (view.at(0) == '+')
        return view.substr(1);
    return view;
}

void read_file(advt::file_reader &reader, location_map_t &locations,
               instructions_list_t<instruction_variant> &instructions)
{
    for (str_line_t line; reader.read_line(line);) {
        lines_views_t views;
        bool is_all_parsed = advt::get_token_list(line, views, " ", true);
        ADVT_ASSERT(is_all_parsed, "Did not parse all of string");

        if (line.find(" at ") != line.npos) {
            lines_views_t views_at;
            bool is_all_parsed = advt::get_token_list(views.at(3), views_at, ",", true);
            ADVT_ASSERT(is_all_parsed, "Did not parse all of string");
            int x = advt::to_arithmetic<int>(views_at.at(0));
            int y = advt::to_arithmetic<int>(views_at.at(1));
            locations[str_line_t(views.at(0))] = advt::xy_pos{ x, y };

        } else if (line.find(" from ") != line.npos) {
            lines_views_t views_at;
            bool is_all_parsed = advt::get_token_list(views.at(2), views_at, ",", true);
            ADVT_ASSERT(is_all_parsed, "Did not parse all of string");
            int x = advt::to_arithmetic<int>(trim_plus(views_at.at(0)));
            int y = advt::to_arithmetic<int>(trim_plus(views_at.at(1)));
            instructions.push_back(
                from_location_instruction{ str_line_t(views.at(0)), advt::xy_pos{ x, y }, str_line_t(views.at(4)) });

        } else if (line.find(" between ") != line.npos) {
            instructions.push_back(between_location_instruction{ str_line_t(views.at(0)), str_line_t(views.at(3)),
                                                                 str_line_t(views.at(5)) });
        } else {
            ADVT_ASSERT(false, "Keyword not found!");
        }
    }
}

void solve_day(advt::file_reader &reader)
{
    location_map_t locations;
    instructions_list_t<instruction_variant> instructions;
    read_file(reader, locations, instructions);

    while (!locations.contains("SHOVEL")) {
        for (auto itr = instructions.begin(); itr != instructions.end();) {
            bool success = instruction_dispatcher::try_calc_position(*itr, locations);
            if (success)
                instructions.erase(itr);
            else
                ++itr;
        }
    }

    advt::xy_pos part1_answer = locations["SHOVEL"];

    atl::println("Day 7:");
    atl::println("{},{}", part1_answer.x, part1_answer.y);
    //atl::println("{}", (*splitters.begin()).second);
}

}