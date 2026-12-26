#pragma once

#include "advent_lib/advent_lib.hpp"
#include <algorithm>
#include <string>
#include <unordered_map>
#include <vector>

namespace day7
{

using str_line_t = std::string;
using lines_views_t = std::vector<std::string_view>;
using location_map_t = std::unordered_map<std::string, advt::xy_pos<int>>;
template <typename t_t>
using instructions_list_t = std::vector<t_t>;

}
