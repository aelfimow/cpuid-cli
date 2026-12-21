#include <bitset>
#include <utility>
#include <stdexcept>
#include <string>

#include "bit_extractor.h"


bit_extractor::bit_extractor(size_t value) :
    m_value { value }
{
}

bit_extractor::~bit_extractor()
{
}

bool bit_extractor::extract(size_t pos) const
{
    validate_bit_index(pos);

    std::bitset<64> value { m_value };

    return value[pos];
}

size_t bit_extractor::extract(size_t from, size_t to) const
{
    validate_bit_index(from);
    validate_bit_index(to);

    std::bitset<64> result { 0 };
    std::bitset<64> value { m_value };

    if (from < to)
    {
        std::swap(from, to);
    }

    size_t pos = 0;
    size_t const end_pos = from - to + 1;
    size_t const offset = to;

    while (pos < end_pos)
    {
        result[pos] = value[pos + offset];
        ++pos;
    }

    return result.to_ullong();
}

size_t bit_extractor::extract(std::pair<size_t, size_t> const &range) const
{
    return extract(range.first, range.second);
}

void bit_extractor::validate_bit_index(size_t index)
{
    if (index >= m_bit_width)
    {
        throw std::out_of_range(
            "bit_extractor: bit index " +
            std::to_string(index) +
            " out of range (max " +
            std::to_string(m_bit_width - 1) + ")");
    }
}
