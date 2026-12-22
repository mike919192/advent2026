
#include "day11_lib/day11_lib.hpp"
#include "day_types/day11_types.hpp"
#include "advent_lib/advent_lib.hpp"
#include "advent_port/advent_port.hpp"

namespace day11
{

enum class operation { add, subtract };

enum class if_condition { none, less_than, greater_than };

using range_t = std::pair<int64_t, int64_t>;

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

    std::optional<range_t> in_range(range_t acc) const
    {
        switch (if_con) {
        case if_condition::none:
            return acc;
        case if_condition::less_than: {
            if (acc.first >= if_value && acc.second >= if_value)
                return {};
            range_t range = { acc.first < if_value ? acc.first : if_value - 1,
                              acc.second < if_value ? acc.second : if_value - 1 };
            return range;
        }
        case if_condition::greater_than: {
            if (acc.first <= if_value && acc.second <= if_value)
                return {};
            range_t range = { acc.first > if_value ? acc.first : if_value + 1,
                              acc.second > if_value ? acc.second : if_value + 1 };
            return range;
        }
        default:
            ADVT_ASSERT(false, "Unknown if condition!");
        }
    }

    std::optional<range_t> out_of_range(range_t acc) const
    {
        switch (if_con) {
        case if_condition::none:
            return {};
        case if_condition::less_than: {
            if (acc.first < if_value && acc.second < if_value)
                return {};
            range_t range = { acc.first >= if_value ? acc.first : if_value,
                              acc.second >= if_value ? acc.second : if_value };
            return range;
        }
        case if_condition::greater_than: {
            if (acc.first > if_value && acc.second > if_value)
                return {};
            range_t range = { acc.first <= if_value ? acc.first : if_value,
                              acc.second <= if_value ? acc.second : if_value };
            return range;
        }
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

    range_t inverse_eval(range_t acc) const
    {
        switch (op) {
        case operation::add:
        {
            auto val1 = acc.first - value;
            auto val2 = acc.second - value;
            return { std::min(val1, val2), std::max(val1, val2) };
        }
        case operation::subtract: 
        {
            auto val1 = value - acc.first;
            auto val2 = value - acc.second;
            return { std::min(val1, val2), std::max(val1, val2) };
        }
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

// struct part2_frame {
//     range_t acc;
//     int count{};
// };

int64_t part2_eval(const std::vector<instruction> &instructions, range_t acc)
{
    // -If there is no if, just do the inverse and add the result
    // -if there is an if
    //     check if the if is immediately false, if it is the unchanged value is added
    //     Do the inverse and check if the if is true, if it is the result of the inverse is added
    std::list<range_t> values_stack;
    std::list<range_t> next_stack;
    values_stack.emplace_back(acc);

    for (size_t i = 0; i < instructions.size(); ++i) {
        atl::println("{}", i);
        while (!values_stack.empty()) {
            auto value = values_stack.front();
            values_stack.pop_front();
            // if (value.count >= instructions.size()) {
            //     ++result_count;
            //     continue;
            // }
            const auto &instr = instructions.at(instructions.size() - i - 1);
            if (instr.if_con == if_condition::none) {
                range_t next_value = instr.inverse_eval(value);
                next_stack.push_back(next_value);
            } else {
                if (auto adj_range = instr.out_of_range(value); adj_range.has_value()) {
                    next_stack.push_back(adj_range.value());
                }
                {
                    range_t next_value = instr.inverse_eval(value);
                    if (auto adj_range = instr.in_range(next_value); adj_range.has_value())
                        next_stack.push_back(adj_range.value());
                }
            }
        }
        values_stack = next_stack;
        next_stack.clear();
        atl::println("{}", values_stack.size());
        // for (auto val : values_stack)
        //     atl::println("{},{}", val.first, val.second);
        // atl::println();
        values_stack.sort();
        // for (auto val : values_stack)
        //     atl::println("{},{}", val.first, val.second);
        // atl::println();
        advt::merge_ranges(values_stack);
        // for (auto val : values_stack)
        //     atl::println("{},{}", val.first, val.second);
        // atl::println();
        atl::println("{}", values_stack.size());
    }
    return std::accumulate(values_stack.begin(), values_stack.end(), 0,
                           [](auto a, auto b) { 
                            return a + (b.second - b.first) + 1; }); // values_stack.size();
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
    auto part2_result = part2_eval(instructions, { 2026, 2026 });

    atl::println("Day 11:");
    atl::println("{}", part1_result);
    atl::println("{}", part2_result);
}

}
