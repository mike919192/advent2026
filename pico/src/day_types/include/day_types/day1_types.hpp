#pragma once

#include <etl/algorithm.h>
#include <etl/string.h>
#include <etl/unordered_map.h>
#include <cstdint>

namespace day1
{

using str_line_t = etl::string<15>;
using id_count_map_t = etl::unordered_map<uint64_t, uint64_t, 512>;

}
