
#include "day6_lib/day6_lib.hpp"
#include "day_types/day6_types.hpp"
#include "advent_lib/advent_lib.hpp"
#include "advent_port/advent_port.hpp"
#include <cstddef>
#include <cstdint>

namespace day6
{

template <typename mat_t>
void print_mat(const mat_t &mat)
{
    if constexpr (true) {
        for (const auto &row : mat) {
            for (const auto &el : row) {
                atl::print("{}\t", el);
                //std::cout << el.num;
                //if (el.denom != 1)
                //    std::cout << '/' << el.denom;
                //std::cout << '\t';
            }
            //std::cout << '\n';
            atl::println();
        }
        //std::cout << "------------------------------------------------------------\n";
        atl::println("------------------------------------------------------------");
    }
}

template <typename mat_t>
void mat_row_reduce_mat(mat_t &mat)
{
    size_t col{ 0 };
    for (size_t i = 0; i < mat.size() && col < mat.at(0).size() - 1; i++) {
        bool swapped{ false };
        //swap to make leading 1 match column count
        if (mat.at(i).at(col) == 0) {
            for (size_t j = i; j < mat.size(); j++) {
                if (j == i)
                    continue;
                if (mat.at(j).at(col) != 0) {
                    mat.at(j).swap(mat.at(i));
                    swapped = true;
                    break;
                }
            }
            if (!swapped) {
                //increment col and try again
                i--;
                col++;
                continue;
            }
        }

        print_mat(mat);

        //scale the first to 1
        if (mat.at(i).at(col) != 1) {
            const auto scale = mat.at(i).at(col);
            for (size_t k = 0; k < mat.at(0).size(); k++)
                mat.at(i).at(k) /= scale;
        }
        if (mat.at(i).at(col) != 1)
            throw std::runtime_error("Row is not started with 1!");

        print_mat(mat);

        //subtract any above and below it
        for (size_t j = 0; j < mat.size(); j++) {
            if (j == i)
                continue;
            if (mat.at(j).at(col) != 0) {
                const auto scale = mat.at(j).at(col);
                //mat.at(j) -= mat.at(i)
                for (size_t k = 0; k < mat.at(0).size(); k++)
                    mat.at(j).at(k) -= mat.at(i).at(k) * scale;
            }
        }

        print_mat(mat);
        col++;
    }

    //remove any rows with all zeros
    for (auto i = mat.begin(); i < mat.end();) {
        if (std::ranges::all_of(*i, [](auto a) { return a == 0; }))
            mat.erase(i);
        else
            ++i;
    }
}

template <typename mat_t>
double mat_multiply_element(const mat_t &A, const mat_t &B, size_t x, size_t y)
{
    size_t size = A.size();
    double sum{};
    for (size_t i = 0; i < size; i++)
        sum += A.at(y).at(i) * B.at(i).at(x);
    return sum;
}

template <typename mat_t>
void mat_multiply(mat_t &ANS, const mat_t &A, const mat_t &B)
{
    ADVT_ASSERT(A.front().size() == B.size(), "Invalid input matrix sizes");
    ADVT_ASSERT(ANS.size() == A.size() && ANS.front().size() == B.front().size(), "Invalid output matrix size");
    for (size_t y = 0; y < ANS.size(); ++y) {
        for (size_t x = 0; x < ANS.front().size(); ++x) {
            ANS.at(y).at(x) = mat_multiply_element(A, B, x, y);
        }
    }
}

using xy_pos = advt::xy_pos<int>;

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
    auto itr = atl::find_if(light_map.begin(), light_map.end(), [n](auto &a) { return a.second.size() == n; });
    while (itr != light_map.end()) {
        lights[itr->first] = itr->second;
        itr = atl::find_if(++itr, light_map.end(), [n](auto &a) { return a.second.size() == n; });
    }
}

void remove_lights(const light_map_t &lights, light_map_t &light_map)
{
    //remove all reference in the original map
    for (auto &new_light : lights)
        light_map.erase(new_light.first);
}

void remove_lights_right_values(const light_map_t &lights, light_map_t &light_map)
{
    //remove all reference in the original map
    for (auto &new_light : lights) {
        for (auto &old_light : light_map) {
            auto itr = atl::find(old_light.second.begin(), old_light.second.end(), new_light.first);
            if (itr != old_light.second.end())
                old_light.second.erase(itr);
        }
    }
}

auto find_point_with_right_value(light_map_t &map, int value)
{
    return atl::find_if(map.begin(), map.end(), [value](auto &a) {
        return atl::any_of(a.second.begin(), a.second.end(), [value](auto a) { return a == value; });
    });
}

void trace_edge(light_map_t corners, light_map_t edges, advt::xy_map<light_xy_map_t> &light_xy_map, int start_corner,
                int start_edge, int i)
{
    int edge1{ 0 };
    //pick corner one
    if (start_corner != -1) {
        edge1 = start_corner;
        corners.erase(edge1);
    } else {
        edge1 = corners.begin()->first;
        corners.erase(edge1);
    }
    xy_pos pos{ i, i };
    xy_pos dir = xy_pos::right();
    light_xy_map.at_pos(pos) = edge1;
    pos += dir;

    if (start_edge != -1) {
        edge1 = start_edge;
        edges.erase(edge1);
        light_xy_map.at_pos(pos) = edge1;
        pos += dir;
    }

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
            if (dir == xy_pos::right())
                dir = xy_pos::down();
            else if (dir == xy_pos::down())
                dir = xy_pos::left();
            else if (dir == xy_pos::left())
                dir = xy_pos::up();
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

    int start_corner{ -1 };
    int start_edge{ -1 };
    advt::xy_map<light_xy_map_t> light_xy_map;
    light_xy_map.resize(41);
    for (auto &map : light_xy_map)
        map.resize(41);

    int i{ 0 };

    while (light_map.size() > 1) {
        //find corner lights
        light_map_t corner_lights;
        find_points_with_n_connections(light_map, corner_lights, 2);
        // for (auto &corner : corner_lights) {
        //     atl::println("{}", corner.first);
        // }

        //find edge lights
        light_map_t edge_lights;
        find_points_with_n_connections(light_map, edge_lights, 3);

        trace_edge(corner_lights, edge_lights, light_xy_map, start_corner, start_edge, i);

        // for (auto &row : light_xy_map) {
        //     for (auto &i : row) {
        //         atl::print("{},", i);
        //     }
        //     atl::println();
        // }

        //remove layer
        remove_lights(corner_lights, light_map);
        remove_lights(edge_lights, light_map);

        if (light_map.size() > 1) {
            auto itr = find_point_with_right_value(light_map, light_xy_map.at_pos({ i + 1, i }));
            ADVT_ASSERT(itr != light_map.end(), "Error finding start corner");
            start_corner = itr->first;

            auto itr2 = find_point_with_right_value(light_map, light_xy_map.at_pos({ i + 2, i }));
            ADVT_ASSERT(itr2 != light_map.end(), "Error finding start edge");
            start_edge = itr2->first;
            ++i;
            // atl::println("{}", start_corner);
            // atl::println("{}", start_edge);
        }

        //remove layer
        remove_lights_right_values(corner_lights, light_map);
        remove_lights_right_values(edge_lights, light_map);
    }

    light_xy_map.at(20).at(20) = light_map.begin()->first;

    xy_pos p1, p2, p3, p2026;
    xy_pos q1{ 47, 30 };
    xy_pos q2{ 29, 59 };
    xy_pos q3{ 56, 35 };

    for (size_t y = 0; y < light_xy_map.size(); ++y) {
        for (size_t x = 0; x < light_xy_map.at(y).size(); ++x) {
            if (light_xy_map.at(y).at(x) == 1)
                p1 = xy_pos{ x, y };
            else if (light_xy_map.at(y).at(x) == 2)
                p2 = xy_pos{ x, y };
            else if (light_xy_map.at(y).at(x) == 3)
                p3 = xy_pos{ x, y };
            else if (light_xy_map.at(y).at(x) == 2026)
                p2026 = xy_pos{ x, y };
        }
    }

    //A * P = Q
    //A = transformation matrix
    //P original points
    //Q transformed points

    //use rref to get inverse of P
    std::vector<std::vector<double>> P(3);
    for (auto &row : P)
        row.resize(6);

    P.at(0).at(0) = p1.x;
    P.at(1).at(0) = p1.y;
    P.at(2).at(0) = 1;
    P.at(0).at(1) = p2.x;
    P.at(1).at(1) = p2.y;
    P.at(2).at(1) = 1;
    P.at(0).at(2) = p3.x;
    P.at(1).at(2) = p3.y;
    P.at(2).at(2) = 1;
    P.at(0).at(3) = 1;
    P.at(1).at(4) = 1;
    P.at(2).at(5) = 1;
    print_mat(P);
    mat_row_reduce_mat(P);
    for (auto &row : P)
        row.erase(row.begin(), row.begin() + 3);
    print_mat(P);

    //A = Q * P^-1
    std::vector<std::vector<double>> Q(3);
    for (auto &row : Q)
        row.resize(3);

    Q.at(0).at(0) = q1.x;
    Q.at(1).at(0) = q1.y;
    Q.at(2).at(0) = 1;
    Q.at(0).at(1) = q2.x;
    Q.at(1).at(1) = q2.y;
    Q.at(2).at(1) = 1;
    Q.at(0).at(2) = q3.x;
    Q.at(1).at(2) = q3.y;
    Q.at(2).at(2) = 1;

    std::vector<std::vector<double>> A(3);
    for (auto &row : A)
        row.resize(3);

    mat_multiply(A, Q, P);

    print_mat(A);

    std::vector<std::vector<double>> P2(3);
    for (auto &row : P2)
        row.resize(1);

    P2.at(0).at(0) = p2026.x;
    P2.at(1).at(0) = p2026.y;
    P2.at(2).at(0) = 1;

    std::vector<std::vector<double>> ANS(3);
    for (auto &row : ANS)
        row.resize(1);

    mat_multiply(ANS, A, P2);

    print_mat(ANS);

    atl::println("Day 6:");
    atl::println("{}", light_map.begin()->first);
    atl::println("{},{}", std::round(ANS.at(0).at(0)), std::round(ANS.at(1).at(0)));
}

}