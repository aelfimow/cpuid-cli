/**
 * @file bit_extractor.h
 * @brief Declaration of the bit_extractor class for extracting single bits and bit ranges.
 */

#ifdef BIT_EXTRACTOR_H
#error Already included
#else
#define BIT_EXTRACTOR_H

#include <utility>
#include <cstddef>

/**
 * @class bit_extractor
 * @brief Helper class for extracting bits and bit ranges from a 64-bit-capable value.
 */
class bit_extractor
{
    public:
        explicit bit_extractor(size_t value);
        ~bit_extractor();

        bool extract(size_t pos) const;

        size_t extract(size_t from, size_t to) const;

        size_t extract(std::pair<size_t, size_t> const &range) const;

    private:
        static constexpr size_t m_bit_width = 64U;

        size_t const m_value;

        static void validate_bit_index(size_t index);

    public:
        bit_extractor() = delete;
};

#endif
