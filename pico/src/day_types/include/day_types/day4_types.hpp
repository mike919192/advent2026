#pragma once

#include <etl/string.h>
#include <etl/string_view.h>
#include <etl/vector.h>

namespace day4
{

using str_line_t = etl::string<15>;
using str_view_t = etl::string_view;
using list_views_t = etl::vector<etl::string_view, 24'000>;
using long_str_t = etl::string<24'000>;

}
