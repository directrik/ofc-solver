#include <gtest/gtest.h>

#include <cstdint>
#include <iterator>
#include <ranges>
#include <vector>

#include "common/bit_iteration.h"

namespace OFC::Tests
{
using namespace Common;

static std::vector<uint64_t> Bits(uint64_t mask)
{
    return BitView{BitIterator<uint64_t>{mask}} | std::ranges::to<std::vector>();
}

static std::vector<uint64_t> BitCombinations(uint64_t mask, uint32_t k)
{
    return BitView{BitCombinationIterator<uint64_t>{mask, k}} | std::ranges::to<std::vector>();
}

TEST(BitIterator, Bits_None)
{
    EXPECT_TRUE(Bits(0).empty());
}

TEST(BitIterator, Bits_One)
{
    std::vector<uint64_t> expected{0b1000};

    EXPECT_EQ(expected, Bits(0b1000));
}

TEST(BitIterator, Bits_Many)
{
    std::vector<uint64_t> expected{0b00000100, 0b00010000, 0b00100000, 0b10000000};

    EXPECT_EQ(expected, Bits(0b10110100));
}

TEST(BitIterator, Bits_FirstAndLast)
{
    std::vector<uint64_t> expected{1UL, 1UL << 63};

    EXPECT_EQ(expected, Bits(1UL | 1UL << 63));
}

TEST(BitIterator, Bits_Full)
{
    EXPECT_EQ(64, Bits(~0UL).size());
}

TEST(BitIterator, Increment)
{
    BitIterator<uint64_t> it{0b110};

    EXPECT_EQ(0b010, *it++);
    EXPECT_EQ(0b100, *it);
    EXPECT_TRUE(++it == std::default_sentinel);
}

TEST(BitIterator, CopyIsIndependent)
{
    BitIterator<uint64_t> it{0b110};
    BitIterator<uint64_t> const copy = it;
    ++it;

    EXPECT_FALSE(it == copy);
    EXPECT_EQ(0b010, *copy);
    EXPECT_EQ(0b100, *it);
}

TEST(BitCombinationIterator, Combinations_None)
{
    EXPECT_TRUE(BitCombinations(0, 1).empty());
    EXPECT_TRUE(BitCombinations(0b1011, 4).empty());
}

TEST(BitCombinationIterator, Combinations_One)
{
    std::vector<uint64_t> expected{0b1011};

    EXPECT_EQ(expected, BitCombinations(0b1011, 3));
}

TEST(BitCombinationIterator, Combinations_Singles)
{
    EXPECT_EQ(Bits(0b10110100), BitCombinations(0b10110100, 1));
}

TEST(BitCombinationIterator, Combinations_Pairs)
{
    std::vector<uint64_t> expected{
        0b00010100,
        0b00100100,
        0b00110000,
        0b10000100,
        0b10010000,
        0b10100000,
    };

    EXPECT_EQ(expected, BitCombinations(0b10110100, 2));
}

TEST(BitCombinationIterator, Combinations_FirstAndLast)
{
    std::vector<uint64_t> expected{
        1UL | 1UL << 62,
        1UL | 1UL << 63,
        1UL << 62 | 1UL << 63,
    };

    EXPECT_EQ(expected, BitCombinations(1UL | 1UL << 62 | 1UL << 63, 2));
}

TEST(BitCombinationIterator, Increment)
{
    BitCombinationIterator<uint64_t> it{0b111, 2};

    EXPECT_EQ(0b011, *it++);
    EXPECT_EQ(0b101, *it);
    EXPECT_EQ(0b110, *++it);
    EXPECT_TRUE(++it == std::default_sentinel);
}

TEST(BitCombinationIterator, CopyIsIndependent)
{
    BitCombinationIterator<uint64_t> it{0b111, 2};
    BitCombinationIterator<uint64_t> const copy = it;
    ++it;

    EXPECT_FALSE(it == copy);
    EXPECT_EQ(0b011, *copy);
    EXPECT_EQ(0b101, *it);
}
}
