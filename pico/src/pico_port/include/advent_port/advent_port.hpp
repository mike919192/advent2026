#pragma once

#include "etl/absolute.h"
#include "etl/optional.h"
#include "etl/print.h"
#include "etl/string.h"
#include "etl/to_arithmetic.h"
#include "etl/to_string.h"
#include "etl/tuple.h"
#include <cassert>
#include <cstdio>

#define ADVT_ASSERT(a, msg) \
    static_cast<void>(a); \
    assert(a)

namespace atl = etl;

namespace advt
{

template <size_t n>
bool getline(etl::string<n> &line, char delim = 0)
{
    line.clear();
    int read_char{ 0 };
    while (read_char = getchar(), read_char != EOF && read_char != '\x1A' && read_char != '\n' && read_char != delim) {
        line.append(1, static_cast<char>(read_char));
    }

    //trim \r if windows line endings are sent
    etl::trim_from_right(line, "\r");

    if (read_char == EOF || read_char == '\x1A')
        return false;
    return true;
}

inline bool get(char &ch)
{
    int read_char = getchar();

    if (read_char == EOF || read_char == '\x1A')
        return false;

    ch = static_cast<char>(read_char);
    return true;
}

class file_reader {
public:
    file_reader()
    {
    }

    template <size_t n>
    bool read_line(etl::string<n> &line)
    {
        return advt::getline(line);
    }

    template <size_t n>
    bool read_line(etl::string<n> &line, char delim)
    {
        return advt::getline(line, delim);
    }

    bool read_char(char &ch)
    {
        return advt::get(ch);
    }
};

template <typename t_t>
t_t to_arithmetic(const etl::string_view &input)
{
    const auto result = etl::to_arithmetic<t_t>(input);
    if (result.error() != etl::to_arithmetic_status::Valid)
        assert(false);
    return result;
}

using etl::to_string;
using etl::get_token;
using etl::get_token_list;
using etl::absolute;

}