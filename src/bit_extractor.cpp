/**
 * @file bit_extractor.cpp
 * @brief Implementation of the bit_extractor class.
 */

#include <bitset>
#include <utility>
#include <stdexcept>
#include <string>

#include "bit_extractor.h"

/**
 * @brief Constructs a bit_extractor for the given source value.
 * @param value Source value from which bits or bit ranges are extracted.
 */
bit_extractor::bit_extractor(size_t value) :
    m_value { value }
{
}

/**
 * @brief Destroys the bit_extractor instance.
 */
bit_extractor::~bit_extractor()
{
}

/**
 * @brief Extracts a single bit at the specified position.
 * @param pos Zero-based bit index in the range [0, 63].
 * @return true if the bit is set, otherwise false.
 * @throws std::out_of_range If @p pos is outside the valid range.
 */
bool bit_extractor::extract(size_t pos) const
{
    validate_bit_index(pos);

    std::bitset<m_bit_width> value { m_value };

    return value[pos];
}

/**
 * @brief Extracts an inclusive bit range between two indices.
 * @param from Start or end index of the bit range in [0, 63].
 * @param to End or start index of the bit range in [0, 63].
 * @return Extracted bit range as an unsigned value starting at bit 0.
 * @throws std::out_of_range If @p from or @p to is outside the valid range.
 */
size_t bit_extractor::extract(size_t from, size_t to) const
{
    validate_bit_index(from);
    validate_bit_index(to);

    std::bitset<m_bit_width> result { 0 };
    std::bitset<m_bit_width> value { m_value };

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

/**
 * @brief Extracts a bit range from a pair of indices.
 * @param range Pair of start and end indices in [0, 63].
 * @return Extracted bit range as an unsigned value starting at bit 0.
 * @throws std::out_of_range If either index in @p range is outside the valid range.
 */
size_t bit_extractor::extract(std::pair<size_t, size_t> const &range) const
{
    return extract(range.first, range.second);
}

/**
 * @brief Validates that a bit index is within the allowed range.
 * @param index Bit index to validate.
 * @throws std::out_of_range If @p index is greater than or equal to m_bit_width.
 */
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
