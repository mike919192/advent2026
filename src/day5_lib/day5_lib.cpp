
#include "day5_lib/day5_lib.hpp"
#include "day_types/day5_types.hpp"
#include "advent_lib/advent_lib.hpp"
#include "advent_port/advent_port.hpp"

namespace day5
{

template <typename t_t, t_t reset_value_t = 0>
struct permutator {
private:
    vector_t<t_t> m_nums{};
    t_t m_max_value;

public:
    permutator(size_t n, t_t max_value) : m_nums(n, reset_value_t), m_max_value(max_value)
    {
    }

    //return false when the permutation repeats
    bool next_permutation()
    {
        for (auto &num : m_nums) {
            if (num == m_max_value) {
                num = reset_value_t;
            } else {
                num++;
                break;
            }
        }
        return !std::ranges::all_of(m_nums, [](auto i) { return i == reset_value_t; });
    }

    std::span<const t_t> get_nums()
    {
        return std::span(m_nums);
    }
};

struct append_button {
    char a{};
    void press(str_line_t &disp_value)
    {
        if (disp_value == "0")
            disp_value.at(0) = a;
        else
            disp_value.append(1, a);
    }
};

struct multiply_button {
    char a{};
    void press(str_line_t &disp_value)
    {
        auto value = advt::to_arithmetic<int>(disp_value);
        auto mult = advt::to_arithmetic<int>(str_view_t(&a, 1));
        value *= mult;
        advt::to_string(value, disp_value);
    }
};

struct divide_button {
    char a{};
    void press(str_line_t &disp_value)
    {
        auto value = advt::to_arithmetic<int>(disp_value);
        auto div = advt::to_arithmetic<int>(str_view_t(&a, 1));
        value /= div;
        advt::to_string(value, disp_value);
    }
};

struct replace_button {
    char a{};
    char b{};
    void press(str_line_t &disp_value)
    {
        auto pos = disp_value.find(a);
        while (pos != disp_value.npos) {
            disp_value.replace(pos, 1, str_line_t(1, b));
            pos = disp_value.find(a, pos + 1);
        }
    }
};

struct oct_button {
    void press(str_line_t &disp_value)
    {
        auto value = advt::to_arithmetic<int>(disp_value);
        disp_value.clear();
        atl::format_to(atl::back_inserter(disp_value), "{:o}", value);
    }
};

struct bksp_button {
    void press(str_line_t &disp_value)
    {
        disp_value.pop_back();
        if (disp_value.empty())
            disp_value = "0";
    }
};

struct noop_button {
    void press(str_line_t &)
    {
    }
};

using button_variant_t =
    atl::variant<append_button, multiply_button, divide_button, replace_button, oct_button, bksp_button, noop_button>;

struct button_dispatcher {
    static void press(button_variant_t &button, str_line_t &display)
    {
        atl::visit([&display](auto &&arg) { arg.press(display); }, button);
    }
};

button_variant_t make_button_variant(str_view_t view)
{
    if (view == "[oct]")
        return oct_button();
    else if (view == "[bksp]")
        return bksp_button();
    else if (view.find('*') != view.npos)
        return multiply_button{ .a = view.at(2) };
    else if (view.find('/') != view.npos)
        return divide_button{ .a = view.at(2) };
    else if (view.find('>') != view.npos)
        return replace_button{ .a = view.at(1), .b = view.at(4) };
    else
        return append_button{ .a = view.at(1) };
}

void parse_buttons(const lines_views_t &views, vector_t<button_variant_t> &buttons)
{
    for (auto view : views)
        buttons.push_back(make_button_variant(view));
}

void solve_day(advt::file_reader &reader)
{
    vector_t<button_variant_t> buttons{ noop_button() };
    for (str_line_t line; reader.read_line(line);) {
        lines_views_t views;
        bool is_all_parsed = advt::get_token_list(line, views, " ", true);
        ADVT_ASSERT(is_all_parsed, "Did not parse all of string");
        parse_buttons(views, buttons);
    }

    permutator<uint8_t> button_perm(3, buttons.size() - 1);
    value_map_t values;
    do {
        str_line_t display("0");
        auto nums = button_perm.get_nums();
        for (auto num : nums) {
            button_dispatcher::press(buttons.at(num), display);
        }
        auto value = advt::to_arithmetic<int>(display);
        values[value]++;
    } while (button_perm.next_permutation());

    int part1_result{ 0 };
    for (auto &value : values) {
        part1_result += value.first;
    }

    atl::println("Day 5:");
    atl::println("{}", part1_result);
    // atl::println("{}", part2_result);
}

}