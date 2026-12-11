
#include "day7_lib/day7_lib.hpp"
#include "day_types/day7_types.hpp"
#include "advent_lib/advent_lib.hpp"
#include "advent_port/advent_port.hpp"

namespace day7
{

atl::string_view trim_plus(atl::string_view view)
{
    if (view.at(0) == '+')
        return view.substr(1);
    return view;
}

size_t find_or_add(std::vector<std::string> &labels, const std::string &label)
{
    auto itr = std::ranges::find(labels, label);
    if (itr == labels.end()) {
        labels.push_back(label);
        return labels.size() - 1;
    }
    return std::distance(labels.begin(), itr);
}

void read_file(advt::file_reader &reader, std::vector<std::string> &labels, std::vector<std::vector<double>> &matrix,
               std::vector<int> &vals)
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
            //locations[str_line_t(views.at(0))] = advt::xy_pos{ x, y };
            auto index = find_or_add(labels, std::string(views.at(0)));
            matrix.emplace_back();
            matrix.back().resize((index + 1) * 2);
            matrix.back().at(index * 2) = 1;
            vals.push_back(x);
            matrix.emplace_back();
            matrix.back().resize((index + 1) * 2);
            matrix.back().at(index * 2 + 1) = 1;
            vals.push_back(y);

        } else if (line.find(" from ") != line.npos) {
            lines_views_t views_at;
            bool is_all_parsed = advt::get_token_list(views.at(2), views_at, ",", true);
            ADVT_ASSERT(is_all_parsed, "Did not parse all of string");
            int x = advt::to_arithmetic<int>(trim_plus(views_at.at(0)));
            int y = advt::to_arithmetic<int>(trim_plus(views_at.at(1)));
            //instructions.push_back(
            //    from_location_instruction{ str_line_t(views.at(0)), advt::xy_pos{ x, y }, str_line_t(views.at(4)) });
            auto index = find_or_add(labels, std::string(views.at(0)));
            auto index2 = find_or_add(labels, std::string(views.at(4)));
            matrix.emplace_back();
            matrix.back().resize((std::max(index, index2) + 1) * 2);
            matrix.back().at(index * 2) = 1;
            matrix.back().at(index2 * 2) = -1;
            vals.push_back(x);
            matrix.emplace_back();
            matrix.back().resize((std::max(index, index2) + 1) * 2);
            matrix.back().at(index * 2 + 1) = 1;
            matrix.back().at(index2 * 2 + 1) = -1;
            vals.push_back(y);

        } else if (line.find(" between ") != line.npos) {
            //instructions.push_back(between_location_instruction{ str_line_t(views.at(0)), str_line_t(views.at(3)),
            //                                                     str_line_t(views.at(5)) });
            auto index = find_or_add(labels, std::string(views.at(0)));
            auto index2 = find_or_add(labels, std::string(views.at(3)));
            auto index3 = find_or_add(labels, std::string(views.at(5)));
            matrix.emplace_back();
            matrix.back().resize((std::max({ index, index2, index3 }) + 1) * 2);
            matrix.back().at(index * 2) = 1;
            matrix.back().at(index2 * 2) = -0.5;
            matrix.back().at(index3 * 2) = -0.5;
            vals.push_back(0);
            matrix.emplace_back();
            matrix.back().resize((std::max({ index, index2, index3 }) + 1) * 2);
            matrix.back().at(index * 2 + 1) = 1;
            matrix.back().at(index2 * 2 + 1) = -0.5;
            matrix.back().at(index3 * 2 + 1) = -0.5;
            vals.push_back(0);
        } else {
            ADVT_ASSERT(false, "Keyword not found!");
        }

        // for(auto & row : matrix) {
        //     for(auto & el : row) {
        //         atl::print("{},", el);
        //     }
        //     atl::println();
        // }
        // atl::println();
    }
}

void solve_day(advt::file_reader &reader)
{
    std::vector<std::string> labels;
    std::vector<std::vector<double>> matrix;
    std::vector<int> vals;
    read_file(reader, labels, matrix, vals);

    std::ofstream outFile("example.txt");

    for (auto &label : labels)
        outFile << label << '\n';
    //atl::println("{}", label);
    outFile << '\n';
    //atl::println();

    for (auto &row : matrix) {
        for (auto &el : row) {
            outFile << el << ',';
            //atl::print("{},", el);
        }
        outFile << '\n';
        //atl::println();
    }
    //atl::println();
    outFile << '\n';

    for (auto &val : vals)
        outFile << val << '\n';
    //atl::println("{}", val);
    atl::println();

    //TODO I solved the linear algebra in octave
    //still need to program it
}

}