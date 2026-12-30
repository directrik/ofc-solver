#include <gtest/gtest.h>
#include <algorithm>

#include "tests/util.h"
#include "game/card_mask.h"

namespace OFC::Tests
{
using namespace Game;

TEST(CardMask, ToFromCard)
{
    for (Card c : ALL_CARDS)
    {
        EXPECT_EQ(c, CardMask::FromCard(c).ToCard());
    }
}

TEST(CardMask, ToCards)
{
    std::vector<Card> cards{CARD_AS, CARD_JC, CARD_5D, CARD_4C};
    CardMask cardMask{cards};

    EXPECT_TRUE(VectorsPermute(cards, cardMask.ToCards()));
}

TEST(CardMask, RankMask)
{
    CardMask cards{std::array{CARD_QS, CARD_QD, CARD_QC, CARD_2C, CARD_3D, CARD_4S, CARD_5C, CARD_5D}};

    EXPECT_EQ(CardMask(std::array{CARD_QS, CARD_QD, CARD_QC}), cards.RankMask(Rank::QUEEN));
    EXPECT_EQ(CardMask(std::array{CARD_2C}), cards.RankMask(Rank::TWO));
    EXPECT_EQ(CardMask(std::array{CARD_5C, CARD_5D}), cards.RankMask(Rank::FIVE));
}

TEST(CardMask, SuitMask)
{
    CardMask cards{std::array{CARD_QS, CARD_QD, CARD_QC, CARD_2C, CARD_3D, CARD_4S, CARD_5C, CARD_5D}};

    EXPECT_EQ(CardMask(std::array{CARD_QS, CARD_4S}), cards.SuitMask(Suit::SPADE));
    EXPECT_EQ(CardMask(std::array{CARD_QD, CARD_3D, CARD_5D}), cards.SuitMask(Suit::DIAMOND));
    EXPECT_EQ(CardMask(std::array{CARD_QC, CARD_2C, CARD_5C}), cards.SuitMask(Suit::CLUB));
    EXPECT_EQ(CardMask(0), cards.SuitMask(Suit::HEART));
}

TEST(CardMask, JokerMask_None)
{
    CardMask cards{std::array{CARD_2C, CARD_AS}};

    EXPECT_TRUE(cards.JokerMask().Empty());
}

TEST(CardMask, JokerMask_One)
{
    CardMask cards{std::array{CARD_2C, CARD_AS}};
    CardMask joker = CardMask::Jokers(1);

    EXPECT_EQ(joker, cards.Union(joker).JokerMask());
    EXPECT_DEATH(joker.ToCard(), "joker");
}

TEST(CardMask, JokerMask_Two)
{
    CardMask cards{std::array{CARD_2C, CARD_AS}};
    CardMask jokers = CardMask::Jokers(2);

    EXPECT_EQ(2, jokers.Count());
    EXPECT_EQ(jokers, cards.Union(jokers).JokerMask());
}

TEST(CardMask, SuitMask_IgnoresJokers)
{
    CardMask cards{std::array{CARD_2C, CARD_5D, CARD_9S}};
    CardMask withJokers = cards.Union(CardMask::Jokers(2));

    for (Suit const s : ALL_SUITS)
    {
        EXPECT_EQ(cards.SuitMask(s), withJokers.SuitMask(s));
    }
}

TEST(CardMask, Ranks_IgnoreJokers)
{
    CardMask cards{std::array{CARD_5D, CARD_9D}};
    CardMask withJokers = cards.Union(CardMask::Jokers(2));

    EXPECT_EQ(Rank::NINE, withJokers.HighestRank());
    EXPECT_EQ(Rank::FIVE, withJokers.LowestRank());
}

TEST(CardMask, CardCombinations_2)
{
    CardMask cards{std::array{CARD_AS, CARD_JC, CARD_5D, CARD_4C}};
    std::vector<std::vector<Card>> expectedCombos{
        {CARD_AS, CARD_JC},
        {CARD_AS, CARD_5D},
        {CARD_AS, CARD_4C},
        {CARD_JC, CARD_5D},
        {CARD_JC, CARD_4C},
        {CARD_5D, CARD_4C},
    };

    std::vector<std::vector<Card>> generatedCombos;
    for (CardMask const combo : cards.Combinations(2))
    {
        generatedCombos.push_back(combo.ToCards());
    }
    EXPECT_TRUE(NestedVectorsPermute(expectedCombos, generatedCombos));
}

TEST(CardMask, CardCombinations_3)
{
    CardMask cards{std::array{CARD_2S, CARD_2C, CARD_2D, CARD_2H}};
    std::vector<std::vector<Card>> expectedCombos{
        {CARD_2S, CARD_2C, CARD_2D},
        {CARD_2S, CARD_2C, CARD_2H},
        {CARD_2S, CARD_2D, CARD_2H},
        {CARD_2C, CARD_2D, CARD_2H},
    };

    std::vector<std::vector<Card>> generatedCombos;
    for (CardMask const combo : cards.Combinations(3))
    {
        generatedCombos.push_back(combo.ToCards());
    }
    EXPECT_TRUE(NestedVectorsPermute(expectedCombos, generatedCombos));
}

TEST(CardMask, CardCombinations_5)
{
    CardMask cards{std::array{CARD_AS, CARD_2S, CARD_3S, CARD_4S, CARD_5S, CARD_6S, CARD_7S}};
    std::vector<std::vector<Card>> expectedCombos{
        {CARD_AS, CARD_2S, CARD_3S, CARD_4S, CARD_5S},
        {CARD_AS, CARD_2S, CARD_3S, CARD_4S, CARD_6S},
        {CARD_AS, CARD_2S, CARD_3S, CARD_4S, CARD_7S},
        {CARD_AS, CARD_2S, CARD_3S, CARD_5S, CARD_6S},
        {CARD_AS, CARD_2S, CARD_3S, CARD_5S, CARD_7S},
        {CARD_AS, CARD_2S, CARD_3S, CARD_6S, CARD_7S},
        {CARD_AS, CARD_2S, CARD_4S, CARD_5S, CARD_6S},
        {CARD_AS, CARD_2S, CARD_4S, CARD_5S, CARD_7S},
        {CARD_AS, CARD_2S, CARD_4S, CARD_6S, CARD_7S},
        {CARD_AS, CARD_2S, CARD_5S, CARD_6S, CARD_7S},
        {CARD_AS, CARD_3S, CARD_4S, CARD_5S, CARD_6S},
        {CARD_AS, CARD_3S, CARD_4S, CARD_5S, CARD_7S},
        {CARD_AS, CARD_3S, CARD_4S, CARD_6S, CARD_7S},
        {CARD_AS, CARD_3S, CARD_5S, CARD_6S, CARD_7S},
        {CARD_AS, CARD_4S, CARD_5S, CARD_6S, CARD_7S},
        {CARD_2S, CARD_3S, CARD_4S, CARD_5S, CARD_6S},
        {CARD_2S, CARD_3S, CARD_4S, CARD_5S, CARD_7S},
        {CARD_2S, CARD_3S, CARD_4S, CARD_6S, CARD_7S},
        {CARD_2S, CARD_3S, CARD_5S, CARD_6S, CARD_7S},
        {CARD_2S, CARD_4S, CARD_5S, CARD_6S, CARD_7S},
        {CARD_3S, CARD_4S, CARD_5S, CARD_6S, CARD_7S},
    };

    std::vector<std::vector<Card>> generatedCombos;
    for (CardMask const combo : cards.Combinations(5))
    {
        generatedCombos.push_back(combo.ToCards());
    }
    EXPECT_TRUE(NestedVectorsPermute(expectedCombos, generatedCombos));
}
}
