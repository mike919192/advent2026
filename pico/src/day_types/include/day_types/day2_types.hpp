#pragma once

#include <etl/array.h>
#include <etl/unordered_map.h>

namespace day2
{

using color_map_t = etl::unordered_map<char, int, 6>;
using color_array_t = etl::array<char, 6>;

}
