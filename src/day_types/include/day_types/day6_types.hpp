#pragma once

#include <algorithm>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace day6
{

using str_line_t = std::string;
using lines_views_t = std::vector<std::string_view>;
using light_map_t = std::unordered_map<int, std::vector<int>>;
using light_xy_map_t = std::vector<std::vector<int>>;

}
