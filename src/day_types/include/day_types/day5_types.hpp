#pragma once

#include <algorithm>
#include <string>
#include <string_view>
#include <unordered_map>
#include <variant>
#include <vector>

namespace day5
{

using str_line_t = std::string;
using str_t = std::string;
using lines_views_t = std::vector<std::string_view>;
using str_view_t = std::string_view;
template <typename t_t>
using vector_t = std::vector<t_t>;
using value_map_t = std::unordered_map<int, int>;
using stack_t = std::vector<str_t>;

}
