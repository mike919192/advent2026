#pragma once

#include <charconv>
#include <cmath>
#include <fstream>
#include <limits>
#include <optional>
#include <print>
#include <stdexcept>
#include <string>

#define ADVT_ASSERT(a, msg) \
    if (!(a))               \
    throw std::runtime_error(msg)

namespace atl = std;

namespace advt
{

class file_reader {
private:
    std::ifstream infile;

public:
    explicit file_reader(const std::string &filename) : infile(filename)
    {
    }

    bool read_line(std::string &line)
    {
        return static_cast<bool>(std::getline(infile, line));
    }

    bool read_line(std::string &line, char delim)
    {
        return static_cast<bool>(std::getline(infile, line, delim));
    }

    bool read_char(char &ch)
    {
        return static_cast<bool>(infile.get(ch));
    }
};

template <typename t_t>
t_t to_arithmetic(const std::string_view &input)
{
    t_t out;
    const std::from_chars_result result = std::from_chars(input.data(), input.data() + input.size(), out);
    if (result.ec == std::errc::invalid_argument || result.ec == std::errc::result_out_of_range) {
        throw std::runtime_error("Error to_arithmetic");
    }
    return out;
}

template <typename t_t>
void to_string(t_t value, std::string &str)
{
    str = std::to_string(value);
}

//*********************************************************************
/// Find first of any of delimiters within the string
//*********************************************************************
template <typename TIterator, typename TPointer>
TIterator find_first_of(TIterator first, TIterator last, TPointer delimiters)
{
    TIterator itr(first);

    while (itr != last) {
        TPointer pd = delimiters;

        while (*pd != 0) {
            if (*itr == *pd) {
                return itr;
            }

            ++pd;
        }

        ++itr;
    }

    return last;
}

//***************************************************************************
/// get_token
//***************************************************************************
template <typename TInput, typename TStringView>
std::optional<TStringView> get_token(const TInput &input, typename TInput::const_pointer delimiters,
                                     const std::optional<TStringView> &last_view, bool ignore_empty_tokens)
{
    typedef typename TInput::const_pointer const_pointer;

    bool token_found = false;
    typename TStringView::size_type position = 0U;
    TStringView view = last_view.value_or(TStringView());
    const_pointer begin_ptr = input.data();

    if (begin_ptr == nullptr) {
        return std::optional<TStringView>();
    }

    const_pointer end_ptr = begin_ptr + input.size();

    while (!token_found) {
        // Does the last view have valid data?
        if (view.data() != nullptr) {
            position = std::distance(begin_ptr, view.data() + view.size() + 1U);

            // Have we reached the end of the string?
            if (position > input.size()) {
                return std::optional<TStringView>();
            }
        }

        // Look for the next token.
        const_pointer first_ptr = begin_ptr + position;
        const_pointer last_ptr = find_first_of(first_ptr, end_ptr, delimiters);

        view = TStringView(first_ptr, std::distance(first_ptr, last_ptr));

        token_found = ((view.size() != 0U) || !ignore_empty_tokens);
    }

    return std::optional<TStringView>(view);
}

//***************************************************************************
/// get_token_list
///\brief Splits a string of tokens to a set of views, according to a set of delimiters.
/// The tokenisation stops if:
///   1. The end of the input text is reached.
///   2. The max_size() of the output container is reached.
///   3. The number of tokens found reaches max_n_tokens.
/// The input container must define <code>const_pointer</code>.
/// The output container must define <code>value_type</code>.
/// The output container must define the member function <code>max_size</code> that returns the maximum size of the container.
/// The output container must define the member function <code>push_back</code> that pushes the view on to the back of the container.
///\param input               The input string.
///\param output              A reference to an output container of string views.
///\param delimiters          A pointer to a string of valid delimiters.
///\param ignore_empty_tokens If <b>true</b> then empty tokens are ignored.
///\param max_n_tokens        The maximum number of tokens to collect. Default tokenise everything.
///\return Returns <b>true</b> if all tokens were added to the list, otherwise <b>false</b>.
//***************************************************************************
template <typename TInput, typename TOutput>
[[nodiscard]] bool get_token_list(const TInput &input, TOutput &output, typename TInput::const_pointer delimiters,
                                  bool ignore_empty_tokens, size_t max_n_tokens = std::numeric_limits<size_t>::max())
{
    typedef typename TOutput::value_type string_view_t;

    std::optional<string_view_t> token;

    size_t count = 0;
    while ((token = get_token(input, delimiters, token, ignore_empty_tokens)) && (count != output.max_size()) &&
           (count != max_n_tokens)) {
        output.push_back(token.value());
        ++count;
    }

    bool all_tokens_found = (token.has_value() == false);

    return all_tokens_found;
}

template <typename T>
constexpr T absolute(T value)
{
    return std::abs(value);
}

}
