#include <gtest/gtest.h>

#include "tests/util.h"
#include "game/types.h"

namespace OFC::Tests
{
using namespace Game;

TEST(Types, ToString)
{
    EXPECT_EQ("2", ToString(Rank::TWO));
    EXPECT_EQ("A", ToString(Rank::ACE));

    EXPECT_EQ("D", ToString(Suit::DIAMOND));
    EXPECT_EQ("S", ToString(Suit::SPADE));
}

TEST(Types, HandKindToString)
{
    EXPECT_EQ("HIGH_CARD", ToString(HandKind::HIGH_CARD));
    EXPECT_EQ("PAIR", ToString(HandKind::PAIR));
    EXPECT_EQ("TWO_PAIR", ToString(HandKind::TWO_PAIR));
    EXPECT_EQ("TRIPS", ToString(HandKind::TRIPS));
    EXPECT_EQ("STRAIGHT", ToString(HandKind::STRAIGHT));
    EXPECT_EQ("FLUSH", ToString(HandKind::FLUSH));
    EXPECT_EQ("FULL_HOUSE", ToString(HandKind::FULL_HOUSE));
    EXPECT_EQ("QUADS", ToString(HandKind::QUADS));
    EXPECT_EQ("STRAIGHT_FLUSH", ToString(HandKind::STRAIGHT_FLUSH));
}
}
