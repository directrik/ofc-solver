#include <gtest/gtest.h>

#include "tests/util.h"
#include "game/hand.h"

namespace OFC::Tests
{
using namespace Game;

TEST(Hand, BeatsOrTies_DifferentKinds)
{
    Hand flush{CardMask{std::array{CARD_2H, CARD_4H, CARD_5H, CARD_7H, CARD_8H}}, HandKind::FLUSH};
    Hand trips{CardMask{std::array{CARD_AC, CARD_AD, CARD_AS}}, HandKind::TRIPS};

    EXPECT_TRUE(flush.BeatsOrTies(trips));
    EXPECT_FALSE(trips.BeatsOrTies(flush));
}

TEST(Hand, BeatsOrTies_Pair)
{
    Hand aces{CardMask{std::array{CARD_AC, CARD_AD}}, HandKind::PAIR};
    Hand otherAces{CardMask{std::array{CARD_AH, CARD_AS}}, HandKind::PAIR};
    Hand kings{CardMask{std::array{CARD_KH, CARD_KS}}, HandKind::PAIR};

    EXPECT_TRUE(aces.BeatsOrTies(kings));
    EXPECT_FALSE(kings.BeatsOrTies(aces));

    EXPECT_TRUE(aces.BeatsOrTies(otherAces));
    EXPECT_TRUE(otherAces.BeatsOrTies(aces));
}

TEST(Hand, BeatsOrTies_Trips)
{
    Hand tens{CardMask{std::array{CARD_TC, CARD_TD, CARD_TH}}, HandKind::TRIPS};
    Hand nines{CardMask{std::array{CARD_9D, CARD_9H, CARD_9S}}, HandKind::TRIPS};

    EXPECT_TRUE(tens.BeatsOrTies(nines));
    EXPECT_FALSE(nines.BeatsOrTies(tens));
    EXPECT_TRUE(tens.BeatsOrTies(tens));
}

TEST(Hand, BeatsOrTies_Quads)
{
    Hand threes{CardMask{std::array{CARD_3C, CARD_3D, CARD_3H, CARD_3S}}, HandKind::QUADS};
    Hand twos{CardMask{std::array{CARD_2C, CARD_2D, CARD_2H, CARD_2S}}, HandKind::QUADS};

    EXPECT_TRUE(threes.BeatsOrTies(twos));
    EXPECT_FALSE(twos.BeatsOrTies(threes));
    EXPECT_TRUE(threes.BeatsOrTies(threes));
}

TEST(Hand, BeatsOrTies_Straight)
{
    Hand wheel{CardMask{std::array{CARD_AC, CARD_2D, CARD_3H, CARD_4S, CARD_5C}}, HandKind::STRAIGHT};
    Hand sixHigh{CardMask{std::array{CARD_2C, CARD_3D, CARD_4H, CARD_5S, CARD_6C}}, HandKind::STRAIGHT};
    Hand kingHigh{CardMask{std::array{CARD_9C, CARD_TD, CARD_JH, CARD_QS, CARD_KC}}, HandKind::STRAIGHT};
    Hand broadway{CardMask{std::array{CARD_TC, CARD_JD, CARD_QH, CARD_KS, CARD_AD}}, HandKind::STRAIGHT};

    EXPECT_TRUE(sixHigh.BeatsOrTies(wheel));
    EXPECT_FALSE(wheel.BeatsOrTies(sixHigh));

    EXPECT_TRUE(kingHigh.BeatsOrTies(sixHigh));
    EXPECT_FALSE(sixHigh.BeatsOrTies(kingHigh));

    EXPECT_TRUE(broadway.BeatsOrTies(kingHigh));
    EXPECT_FALSE(kingHigh.BeatsOrTies(broadway));

    EXPECT_TRUE(broadway.BeatsOrTies(wheel));
    EXPECT_FALSE(wheel.BeatsOrTies(broadway));
}

TEST(Hand, BeatsOrTies_StraightTie)
{
    Hand straight{CardMask{std::array{CARD_5C, CARD_6D, CARD_7H, CARD_8S, CARD_9C}}, HandKind::STRAIGHT};
    Hand otherSuits{CardMask{std::array{CARD_5D, CARD_6H, CARD_7S, CARD_8C, CARD_9D}}, HandKind::STRAIGHT};

    EXPECT_TRUE(straight.BeatsOrTies(otherSuits));
    EXPECT_TRUE(otherSuits.BeatsOrTies(straight));
}

TEST(Hand, BeatsOrTies_StraightFlush)
{
    Hand wheel{CardMask{std::array{CARD_AC, CARD_2C, CARD_3C, CARD_4C, CARD_5C}}, HandKind::STRAIGHT_FLUSH};
    Hand sixHigh{CardMask{std::array{CARD_2D, CARD_3D, CARD_4D, CARD_5D, CARD_6D}}, HandKind::STRAIGHT_FLUSH};
    Hand royal{CardMask{std::array{CARD_TH, CARD_JH, CARD_QH, CARD_KH, CARD_AH}}, HandKind::STRAIGHT_FLUSH};
    Hand otherRoyal{CardMask{std::array{CARD_TS, CARD_JS, CARD_QS, CARD_KS, CARD_AS}}, HandKind::STRAIGHT_FLUSH};

    EXPECT_TRUE(sixHigh.BeatsOrTies(wheel));
    EXPECT_FALSE(wheel.BeatsOrTies(sixHigh));

    EXPECT_TRUE(royal.BeatsOrTies(sixHigh));
    EXPECT_FALSE(sixHigh.BeatsOrTies(royal));

    EXPECT_TRUE(royal.BeatsOrTies(otherRoyal));
    EXPECT_TRUE(otherRoyal.BeatsOrTies(royal));
}

TEST(Hand, BeatsOrTies_FlushHighestCard)
{
    Hand aceHigh{CardMask{std::array{CARD_2H, CARD_3H, CARD_4H, CARD_6H, CARD_AH}}, HandKind::FLUSH};
    Hand kingHigh{CardMask{std::array{CARD_8S, CARD_TS, CARD_JS, CARD_QS, CARD_KS}}, HandKind::FLUSH};

    EXPECT_TRUE(aceHigh.BeatsOrTies(kingHigh));
    EXPECT_FALSE(kingHigh.BeatsOrTies(aceHigh));
}

TEST(Hand, BeatsOrTies_FlushLowestCard)
{
    Hand better{CardMask{std::array{CARD_3C, CARD_7C, CARD_9C, CARD_JC, CARD_AC}}, HandKind::FLUSH};
    Hand worse{CardMask{std::array{CARD_2D, CARD_7D, CARD_9D, CARD_JD, CARD_AD}}, HandKind::FLUSH};

    EXPECT_TRUE(better.BeatsOrTies(worse));
    EXPECT_FALSE(worse.BeatsOrTies(better));
}

TEST(Hand, BeatsOrTies_FlushTie)
{
    Hand clubs{CardMask{std::array{CARD_2C, CARD_7C, CARD_9C, CARD_JC, CARD_AC}}, HandKind::FLUSH};
    Hand spades{CardMask{std::array{CARD_2S, CARD_7S, CARD_9S, CARD_JS, CARD_AS}}, HandKind::FLUSH};

    EXPECT_TRUE(clubs.BeatsOrTies(spades));
    EXPECT_TRUE(spades.BeatsOrTies(clubs));
}

TEST(Hand, BeatsOrTies_FullHouseTrips)
{
    Hand kingsFullOfTwos{CardMask{std::array{CARD_KC, CARD_KD, CARD_KH, CARD_2C, CARD_2D}}, HandKind::FULL_HOUSE};
    Hand queensFullOfAces{CardMask{std::array{CARD_QC, CARD_QD, CARD_QH, CARD_AC, CARD_AD}}, HandKind::FULL_HOUSE};
    Hand threesFullOfFours{CardMask{std::array{CARD_3C, CARD_3D, CARD_3H, CARD_4C, CARD_4D}}, HandKind::FULL_HOUSE};

    EXPECT_TRUE(kingsFullOfTwos.BeatsOrTies(queensFullOfAces));
    EXPECT_FALSE(queensFullOfAces.BeatsOrTies(kingsFullOfTwos));

    EXPECT_TRUE(queensFullOfAces.BeatsOrTies(threesFullOfFours));
    EXPECT_FALSE(threesFullOfFours.BeatsOrTies(queensFullOfAces));
}

TEST(Hand, BeatsOrTies_FullHousePair)
{
    Hand eightsFullOfKings{CardMask{std::array{CARD_8C, CARD_8D, CARD_8H, CARD_KC, CARD_KD}}, HandKind::FULL_HOUSE};
    Hand eightsFullOfTwos{CardMask{std::array{CARD_8C, CARD_8D, CARD_8H, CARD_2C, CARD_2D}}, HandKind::FULL_HOUSE};

    EXPECT_TRUE(eightsFullOfKings.BeatsOrTies(eightsFullOfTwos));
    EXPECT_FALSE(eightsFullOfTwos.BeatsOrTies(eightsFullOfKings));
}

TEST(Hand, BeatsOrTies_FullHouseSwappedRanks)
{
    Hand kingsFullOfQueens{CardMask{std::array{CARD_KC, CARD_KD, CARD_KH, CARD_QC, CARD_QD}}, HandKind::FULL_HOUSE};
    Hand queensFullOfKings{CardMask{std::array{CARD_QC, CARD_QD, CARD_QH, CARD_KC, CARD_KD}}, HandKind::FULL_HOUSE};

    EXPECT_TRUE(kingsFullOfQueens.BeatsOrTies(queensFullOfKings));
    EXPECT_FALSE(queensFullOfKings.BeatsOrTies(kingsFullOfQueens));
}

TEST(Hand, BeatsOrTies_FullHouseTie)
{
    Hand fullHouse{CardMask{std::array{CARD_8C, CARD_8D, CARD_8H, CARD_KC, CARD_KD}}, HandKind::FULL_HOUSE};
    Hand otherSuits{CardMask{std::array{CARD_8D, CARD_8H, CARD_8S, CARD_KH, CARD_KS}}, HandKind::FULL_HOUSE};

    EXPECT_TRUE(fullHouse.BeatsOrTies(otherSuits));
    EXPECT_TRUE(otherSuits.BeatsOrTies(fullHouse));
}
}
