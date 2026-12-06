#pragma once

#include <etl/string.h>
#include <etl/string_view.h>
#include <etl/unordered_map.h>
#include <etl/vector.h>

namespace day5
{

using str_line_t = etl::string<64>;
using str_t = etl::string<7>;
using lines_views_t = etl::vector<etl::string_view, 16>;
using str_view_t = etl::string_view;
template <typename t_t>
using vector_t = etl::vector<t_t, 16>;
using value_map_t = etl::unordered_map<int, int, 9000>;
using stack_t = etl::vector<str_t, 3000>;

}
