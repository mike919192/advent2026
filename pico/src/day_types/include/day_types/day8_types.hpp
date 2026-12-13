#pragma once

#include "etl/string.h"
#include "etl/string_view.h"
#include "etl/vector.h"

namespace day8
{

template <size_t n>
using string_t = etl::string<n>;
template <typename t_t, size_t n>
using vector_t = etl::vector<t_t, n>;

}
