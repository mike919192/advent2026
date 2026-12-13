#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace day8
{

template <size_t n>
using string_t = std::string;
template <typename t_t, size_t n>
using vector_t = std::vector<t_t>;

}
