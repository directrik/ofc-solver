#include <gtest/gtest.h>

#include "tests/util.h"
#include "game/card.h"

namespace OFC::Tests
{
using namespace Game;

TEST(Card, Compare)
{
    Card AS{Rank::ACE, Suit::SPADE};

    EXPECT_EQ(AS, CARD_AS);
    EXPECT_TRUE(CARD_AS > CARD_JC);
    EXPECT_TRUE(CARD_JC < CARD_AS);
}

TEST(Card, ToString)
{
    EXPECT_EQ("AS", CARD_AS.ToString());
    EXPECT_EQ("3C", CARD_3C.ToString());
}
}
