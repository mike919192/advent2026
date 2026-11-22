#pragma once

#include "advent_port/advent_port.hpp"

namespace day1
{

void solve_day(advt::file_reader &reader);

struct safe_part1 {
    int current_position{ 0 };
    int count_zero{ 0 };

    void turn(int rotation)
    {
        current_position += rotation;
        while (current_position < 0)
            current_position += 100;
        while (current_position >= 100)
            current_position -= 100;

        if (current_position == 0)
            count_zero++;
    }
};

struct safe_part2_2 {
    int current_position{ 0 };
    int count_zero{ 0 };

    void turn(int rotation)
    {
        const int goto_position = current_position + rotation;
        const int direction = rotation > 0 ? 100 : -100;
        const auto limits = atl::minmax(current_position, goto_position);
        int check = rotation > 0 ? 100 : 0;
        if (current_position == 0 && direction == -100)
            check += direction;
        while (limits.first < check && check < limits.second) {
            check += direction;
            count_zero++;
        }
        current_position = goto_position;
        while (current_position < 0) {
            current_position += 100;
        }
        while (current_position >= 100) {
            current_position -= 100;
        }
        if (current_position == 0)
            count_zero++;
    }
};

}
