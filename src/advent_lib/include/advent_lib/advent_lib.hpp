#pragma once

#include "advent_port/advent_port.hpp"

namespace advt
{

template <typename t_t = int>
t_t char_to_int(char in)
{
    ADVT_ASSERT(in >= '0' && in <= '9', "Char is not a number!");

    return static_cast<t_t>(in - '0');
}

template <typename t_t = int>
struct xy_pos {
    t_t x{ 0 };
    t_t y{ 0 };

    // compound assignment (does not need to be a member,
    // but often is, to modify the private members)
    xy_pos &operator+=(const xy_pos &rhs)
    {
        x += rhs.x;
        y += rhs.y;
        return *this; // return the result by reference
    }

    xy_pos &operator+=(t_t rhs)
    {
        x += rhs;
        y += rhs;
        return *this; // return the result by reference
    }

    xy_pos &operator-=(const xy_pos &rhs)
    {
        x -= rhs.x;
        y -= rhs.y;
        return *this; // return the result by reference
    }

    xy_pos &operator-=(t_t rhs)
    {
        x -= rhs;
        y -= rhs;
        return *this; // return the result by reference
    }

    xy_pos &operator*=(t_t rhs)
    {
        x *= rhs;
        y *= rhs;
        return *this; // return the result by reference
    }

    xy_pos &operator/=(t_t rhs)
    {
        x /= rhs;
        y /= rhs;
        return *this; // return the result by reference
    }

    // friends defined inside class body are inline and are hidden from non-ADL lookup
    // passing lhs by value helps optimize chained a+b+c
    // otherwise, both parameters may be const references
    friend xy_pos operator+(xy_pos lhs, const xy_pos &rhs)
    {
        lhs += rhs; // reuse compound assignment
        return lhs; // return the result by value (uses move constructor)
    }

    friend xy_pos operator+(xy_pos lhs, t_t rhs)
    {
        lhs += rhs; // reuse compound assignment
        return lhs; // return the result by value (uses move constructor)
    }

    friend xy_pos operator-(xy_pos lhs, const xy_pos &rhs)
    {
        lhs -= rhs; // reuse compound assignment
        return lhs; // return the result by value (uses move constructor)
    }

    friend xy_pos operator-(xy_pos lhs, t_t rhs)
    {
        lhs -= rhs; // reuse compound assignment
        return lhs; // return the result by value (uses move constructor)
    }

    friend xy_pos operator*(xy_pos lhs, t_t rhs)
    {
        lhs *= rhs;
        return lhs;
    }

    friend xy_pos operator/(xy_pos lhs, t_t rhs)
    {
        lhs /= rhs;
        return lhs;
    }

    xy_pos operator-() const
    {
        return xy_pos{ -x, -y };
    }

    friend bool operator<(const xy_pos &lhs, const xy_pos &rhs)
    {
        return atl::tie(lhs.y, lhs.x) < atl::tie(rhs.y, rhs.x); // keep the same order
    }

    friend bool operator>(const xy_pos &lhs, const xy_pos &rhs)
    {
        return rhs < lhs;
    }

    friend bool operator<=(const xy_pos &lhs, const xy_pos &rhs)
    {
        return !(lhs > rhs);
    }

    friend bool operator>=(const xy_pos &lhs, const xy_pos &rhs)
    {
        return !(lhs < rhs);
    }

    friend bool operator==(const xy_pos &lhs, const xy_pos &rhs)
    {
        return atl::tie(lhs.y, lhs.x) == atl::tie(rhs.y, rhs.x);
    }

    friend bool operator!=(const xy_pos &lhs, const xy_pos &rhs)
    {
        return !(lhs == rhs);
    }

    static constexpr xy_pos<t_t> right()
    {
        return xy_pos<t_t>{ 1, 0 };
    }

    static constexpr xy_pos<t_t> down()
    {
        return xy_pos<t_t>{ 0, 1 };
    }

    static constexpr xy_pos<t_t> left()
    {
        return xy_pos<t_t>{ -1, 0 };
    }

    static constexpr xy_pos<t_t> up()
    {
        return xy_pos<t_t>{ 0, -1 };
    }
};

static constexpr xy_pos xy_right{ 1, 0 };
static constexpr xy_pos xy_down{ 0, 1 };
static constexpr xy_pos xy_left{ -1, 0 };
static constexpr xy_pos xy_up{ 0, -1 };

template <typename t_t>
inline bool is_pos_on_map(const xy_pos<t_t> &pos, const xy_pos<t_t> &dim)
{
    return pos.x >= 0 && pos.y >= 0 && pos.x < dim.x && pos.y < dim.y;
}

template <typename t_t>
struct xy_map : public t_t {
    template <typename u_t>
    auto &&at_pos(const xy_pos<u_t> &pos) const
    {
        return this->at(pos.y).at(pos.x);
    }

    template <typename u_t>
    auto &&at_pos(const xy_pos<u_t> &pos)
    {
        return this->at(pos.y).at(pos.x);
    }

    auto &&at_pos(int x, int y) const
    {
        return this->at(y).at(x);
    }

    auto &&at_pos(int x, int y)
    {
        return this->at(y).at(x);
    }

    template <typename u_t>
    auto get_dim() const
    {
        return advt::xy_pos<u_t>{ this->front().size(), this->size() };
    }
};

//this algorithm requires the ranges to be sorted
//t_t is a container of pairs, example std::vector<std::pair>
template <typename t_t>
void merge_ranges(t_t &id_ranges)
{
    for (auto i = id_ranges.begin(); i != id_ranges.end(); ++i) {
        for (auto j = std::next(i); j != id_ranges.end();) {
            //if (i) second is greater than (j) first than we can merge
            //-1 because we can merge a range that ends with 19 and the next begins with 20
            if ((*i).second >= (*j).first - 1) {
                //(j) second can be less than (i) if the 2nd range is within the first
                (*i).second = std::max((*i).second, (*j).second);
                j = id_ranges.erase(j);
            } else {
                break;
            }
        }
    }
}

}

template <typename t_t>
struct atl::hash<advt::xy_pos<t_t>> {
    size_t operator()(const advt::xy_pos<t_t> &k) const
    {
        // Compute individual hash values for fields
        // and combine them using XOR
        // and bit shifting:

        return hash<t_t>{}(k.x) ^ (hash<t_t>{}(k.y) << 1U);
    }
};
