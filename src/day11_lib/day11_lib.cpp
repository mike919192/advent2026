
#include "day11_lib/day11_lib.hpp"
#include "day_types/day11_types.hpp"
#include "advent_lib/advent_lib.hpp"
#include "advent_port/advent_port.hpp"

namespace day11
{

enum class operation { add, subtract };

enum class if_condition { none, less_than, greater_than };

struct instruction {
    int64_t value{};
    int64_t if_value{};
    operation op{};
    if_condition if_con{};

    bool eval_if(int64_t acc) const
    {
        switch (if_con) {
        case if_condition::none:
            return true;
        case if_condition::less_than:
            return acc < if_value;
        case if_condition::greater_than:
            return acc > if_value;
        default:
            ADVT_ASSERT(false, "Unknown if condition!");
        }
    }

    int64_t forward_eval(int64_t acc) const
    {
        switch (op) {
        case operation::add:
            return acc + value;
        case operation::subtract:
            return value - acc;
        default:
            ADVT_ASSERT(false, "Unknown operation!");
        }
    }

    int64_t inverse_eval(int64_t acc) const
    {
        switch (op) {
        case operation::add:
            return acc - value;
        case operation::subtract:
            return value - acc;
        default:
            ADVT_ASSERT(false, "Unknown operation!");
        }
    }
};

int64_t part1_eval(const std::vector<instruction> &instructions, int64_t acc)
{
    for (const auto &instruction : instructions) {
        if (instruction.eval_if(acc))
            acc = instruction.forward_eval(acc);
    }

    return acc;
}

struct part2_frame {
    int64_t acc{};
    int count{};
};

int64_t part2_eval(const std::vector<instruction> &instructions, int64_t acc)
{
    // -If there is no if, just do the inverse and add the result
    // -if there is an if
    //     check if the if is immediately false, if it is the unchanged value is added
    //     Do the inverse and check if the if is true, if it is the result of the inverse is added
    std::vector<part2_frame> values_stack;
    values_stack.emplace_back(acc, 0);
    int64_t count{};

    while (!values_stack.empty()) {
        auto value = values_stack.back();
        values_stack.pop_back();
        if (value.count >= instructions.size()) {
            ++count;
            continue;
        }
        const auto &instr = instructions.at(instructions.size() - value.count - 1);
        if (instr.if_con == if_condition::none) {
            part2_frame next_value{ instr.inverse_eval(value.acc), value.count + 1 };
            values_stack.push_back(next_value);
        } else {
            if (!instr.eval_if(value.acc)) {
                part2_frame next_value{ value.acc, value.count + 1 };
                values_stack.push_back(next_value);
            } 
            {
                part2_frame next_value{ instr.inverse_eval(value.acc), value.count + 1 };
                if (instr.eval_if(next_value.acc))
                    values_stack.push_back(next_value);
            }
        }
    }
    return count;
}

void solve_day(advt::file_reader &reader)
{
    std::vector<instruction> instructions;
    for (str_line_t line; reader.read_line(line);) {
        std::vector<std::string_view> views;
        bool is_all_parsed = advt::get_token_list(line, views, " ", true);
        ADVT_ASSERT(is_all_parsed, "Did not parse all of string");
        instruction instr;

        //first check for if
        if (views.size() == 9) {
            instr.if_value = advt::to_arithmetic<int64_t>(views.at(8));
            if (views.at(7) == "<") {
                instr.if_con = if_condition::less_than;
            } else {
                instr.if_con = if_condition::greater_than;
            }
        }

        if (views.at(3) == "+") {
            instr.value = advt::to_arithmetic<int64_t>(views.at(4));
            instr.op = operation::add;
        } else {
            instr.value = advt::to_arithmetic<int64_t>(views.at(2));
            instr.op = operation::subtract;
        }
        instructions.push_back(instr);
    }

    auto part1_result = part1_eval(instructions, 2026);
    auto part2_result = part2_eval(instructions, 2026);

    atl::println("Day 11:");
    atl::println("{}", part1_result);
    atl::println("{}", part2_result);
}

}
