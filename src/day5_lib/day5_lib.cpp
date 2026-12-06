
#include "day5_lib/day5_lib.hpp"
#include "day_types/day5_types.hpp"
#include "advent_lib/advent_lib.hpp"
#include "advent_port/advent_port.hpp"

namespace day5
{

struct append_button {
    char a{};
    void press(str_line_t &disp_value) const
    {
        if (disp_value == "0")
            disp_value.at(0) = a;
        else
            disp_value.append(1, a);
    }
};

struct multiply_button {
    char a{};
    void press(str_line_t &disp_value) const
    {
        auto value = advt::to_arithmetic<int>(disp_value);
        auto mult = advt::to_arithmetic<int>(str_view_t(&a, 1));
        value *= mult;
        advt::to_string(value, disp_value);
    }
};

struct divide_button {
    char a{};
    void press(str_line_t &disp_value) const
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
    void press(str_line_t &disp_value) const
    {
        auto pos = disp_value.find(a);
        while (pos != disp_value.npos) {
            disp_value.replace(pos, 1, str_line_t(1, b));
            pos = disp_value.find(a, pos + 1);
        }
    }
};

struct oct_button {
    void press(str_line_t &disp_value) const
    {
        auto value = advt::to_arithmetic<int>(disp_value);
        disp_value.clear();
        atl::format_to(atl::back_inserter(disp_value), "{:o}", value);
    }
};

struct bksp_button {
    void press(str_line_t &disp_value) const
    {
        disp_value.pop_back();
        if (disp_value.empty())
            disp_value = "0";
    }
};

struct noop_button {
    void press(str_line_t &) const
    {
    }
};

using button_variant_t =
    atl::variant<append_button, multiply_button, divide_button, replace_button, oct_button, bksp_button, noop_button>;

struct button_dispatcher {
    static void press(const button_variant_t &button, str_line_t &display)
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

void part1_try_button(const vector_t<button_variant_t> &buttons, const button_variant_t &button, value_map_t &values,
                      str_line_t &display, int depth)
{
    if (depth >= 3) {
        auto value = advt::to_arithmetic<int>(display);
        values[value]++;
        return;
    }
    button_dispatcher::press(button, display);
    for (auto &butt : buttons) {
        auto display2 = display;
        part1_try_button(buttons, butt, values, display2, depth + 1);
    }
}

void part1_try_buttons(const vector_t<button_variant_t> &buttons, value_map_t &values)
{
    for (auto &button : buttons) {
        str_line_t display("0");
        part1_try_button(buttons, button, values, display, 0);
    }
}

void part2_try_button(const vector_t<button_variant_t> &buttons, const button_variant_t &button, value_map_t &values,
                      str_line_t &display, int depth)
{
    {
        auto display2 = display;
        button_dispatcher::press(button, display2);
        if (display2.length() <= 4)
            display = display2;
    }
    auto value = advt::to_arithmetic<int>(display);
    if (values.contains(value))
        return;
    else
        values[value]++;
    for (auto &butt : buttons) {
        auto display2 = display;
        part2_try_button(buttons, butt, values, display2, depth + 1);
    }
}

void part2_try_buttons(const vector_t<button_variant_t> &buttons, value_map_t &values)
{
    for (auto &button : buttons) {
        str_line_t display("0");
        part2_try_button(buttons, button, values, display, 0);
    }
}

void solve_day(advt::file_reader &reader)
{
    vector_t<button_variant_t> buttons{ noop_button() };
    for (str_line_t line; reader.read_line(line);) {
        lines_views_t views;
        bool is_all_parsed = advt::get_token_list(line, views, " ", true);
        ADVT_ASSERT(is_all_parsed, "Did not parse all of string");
        for (auto view : views)
            buttons.push_back(make_button_variant(view));
    }

    int64_t part1_result{ 0 };
    int64_t part2_result{ 0 };

    {
        value_map_t values;
        part1_try_buttons(buttons, values);
        for (auto &value : values) {
            part1_result += value.first;
        }
    }
    {
        value_map_t values;
        part2_try_buttons(buttons, values);
        for (auto &value : values) {
            part2_result += value.first;
        }
    }

    atl::println("Day 5:");
    atl::println("{}", part1_result);
    atl::println("{}", part2_result);
}

}