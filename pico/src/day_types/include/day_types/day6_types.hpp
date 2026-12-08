#pragma once

#include <etl/string.h>
#include <etl/string_view.h>
#include <etl/unordered_map.h>
#include <etl/vector.h>

namespace day6
{

using str_line_t = etl::string<15>;
using lines_views_t = etl::vector<etl::string_view, 8>;
using light_map_t = etl::unordered_map<int16_t, etl::vector<int16_t, 4>, 1600>;
using light_xy_map_t = etl::vector<etl::vector<int16_t, 41>, 41>;

}
