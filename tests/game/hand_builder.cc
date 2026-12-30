#include <gtest/gtest.h>

#include "tests/util.h"
#include "game/hand_builder.h"

namespace OFC::Tests
{
using namespace Game;

TEST(HandBuilder, Trips_One)
{
    std::vector<Card> cards{CARD_2C, CARD_2D, CARD_2S}; 
    CardMask tripDeuces{cards};
    HandBuilder builder;
    builder.Build(tripDeuces);
    
    std::vector<Hand> expectedTrips{Hand{tripDeuces, HandKind::TRIPS}};
    std::vector<Hand> actualTrips = builder.GetHands(HandKind::TRIPS);

    EXPECT_EQ(expectedTrips, actualTrips);
}

TEST(HandBuilder, Trips_FromQuads)
{
    std::vector<Card> cards{CARD_2C, CARD_2D, CARD_2S, CARD_2H}; 
    CardMask mask{cards};
    HandBuilder builder;
    builder.Build(mask);
    
    std::vector<Hand> expectedTrips{
        Hand{CardMask{std::array{CARD_2C, CARD_2D, CARD_2S}}, HandKind::TRIPS},
        Hand{CardMask{std::array{CARD_2C, CARD_2D, CARD_2H}}, HandKind::TRIPS},
        Hand{CardMask{std::array{CARD_2C, CARD_2S, CARD_2H}}, HandKind::TRIPS},
        Hand{CardMask{std::array{CARD_2D, CARD_2S, CARD_2H}}, HandKind::TRIPS},
    };
    std::vector<Hand> actualTrips = builder.GetHands(HandKind::TRIPS);

    EXPECT_TRUE(VectorsPermute(expectedTrips, actualTrips));
}

TEST(HandBuilder, Straight_Wheels)
{
    std::vector<Card> cards{CARD_AC, CARD_AS, CARD_2D, CARD_3S, CARD_3H, CARD_3C, CARD_4C, CARD_5C, CARD_7C, CARD_KC}; 
    CardMask mask{cards};
    HandBuilder builder;
    builder.Build(mask);
    
    std::vector<Hand> expectedStraights{
        Hand{CardMask{std::array{CARD_AC, CARD_2D, CARD_3H, CARD_4C, CARD_5C}}, HandKind::STRAIGHT},
        Hand{CardMask{std::array{CARD_AC, CARD_2D, CARD_3S, CARD_4C, CARD_5C}}, HandKind::STRAIGHT},
        Hand{CardMask{std::array{CARD_AC, CARD_2D, CARD_3C, CARD_4C, CARD_5C}}, HandKind::STRAIGHT},
        Hand{CardMask{std::array{CARD_AS, CARD_2D, CARD_3H, CARD_4C, CARD_5C}}, HandKind::STRAIGHT},
        Hand{CardMask{std::array{CARD_AS, CARD_2D, CARD_3S, CARD_4C, CARD_5C}}, HandKind::STRAIGHT},
        Hand{CardMask{std::array{CARD_AS, CARD_2D, CARD_3C, CARD_4C, CARD_5C}}, HandKind::STRAIGHT},
    };
    std::vector<Hand> actualStraights = builder.GetHands(HandKind::STRAIGHT);

    EXPECT_TRUE(VectorsPermute(expectedStraights, actualStraights));
}

TEST(HandBuilder, Straight_Broadway)
{
    std::vector<Card> cards{CARD_AC, CARD_AS, CARD_KD, CARD_QS, CARD_QH, CARD_QC, CARD_JC, CARD_TC, CARD_7C, CARD_8C}; 
    CardMask mask{cards};
    HandBuilder builder;
    builder.Build(mask);
    
    std::vector<Hand> expectedStraights{
        Hand{CardMask{std::array{CARD_AC, CARD_KD, CARD_QH, CARD_JC, CARD_TC}}, HandKind::STRAIGHT},
        Hand{CardMask{std::array{CARD_AC, CARD_KD, CARD_QS, CARD_JC, CARD_TC}}, HandKind::STRAIGHT},
        Hand{CardMask{std::array{CARD_AC, CARD_KD, CARD_QC, CARD_JC, CARD_TC}}, HandKind::STRAIGHT},
        Hand{CardMask{std::array{CARD_AS, CARD_KD, CARD_QH, CARD_JC, CARD_TC}}, HandKind::STRAIGHT},
        Hand{CardMask{std::array{CARD_AS, CARD_KD, CARD_QS, CARD_JC, CARD_TC}}, HandKind::STRAIGHT},
        Hand{CardMask{std::array{CARD_AS, CARD_KD, CARD_QC, CARD_JC, CARD_TC}}, HandKind::STRAIGHT},
    };
    std::vector<Hand> actualStraights = builder.GetHands(HandKind::STRAIGHT);

    EXPECT_TRUE(VectorsPermute(expectedStraights, actualStraights));
}

TEST(HandBuilder, Straight_Overlapping)
{
    std::vector<Card> cards{CARD_4C, CARD_5C, CARD_6C, CARD_7C, CARD_8C, CARD_9C, CARD_TC, CARD_TD}; 
    CardMask mask{cards};
    HandBuilder builder;
    builder.Build(mask);
    
    std::vector<Hand> expectedStraights{
        Hand{CardMask{std::array{CARD_4C, CARD_5C, CARD_6C, CARD_7C, CARD_8C}}, HandKind::STRAIGHT},
        Hand{CardMask{std::array{CARD_5C, CARD_6C, CARD_7C, CARD_8C, CARD_9C}}, HandKind::STRAIGHT},
        Hand{CardMask{std::array{CARD_6C, CARD_7C, CARD_8C, CARD_9C, CARD_TC}}, HandKind::STRAIGHT},
        Hand{CardMask{std::array{CARD_6C, CARD_7C, CARD_8C, CARD_9C, CARD_TD}}, HandKind::STRAIGHT},
    };
    std::vector<Hand> actualStraights = builder.GetHands(HandKind::STRAIGHT);

    EXPECT_TRUE(VectorsPermute(expectedStraights, actualStraights));
}

TEST(HandBuilder, Pair_None)
{
    std::vector<Card> cards{CARD_2C, CARD_5D, CARD_9H, CARD_JS, CARD_AC};
    CardMask mask{cards};
    HandBuilder builder;
    builder.Build(mask);

    EXPECT_TRUE(builder.GetHands(HandKind::PAIR).empty());
}

TEST(HandBuilder, Pair_One)
{
    std::vector<Card> cards{CARD_7D, CARD_7S, CARD_9H, CARD_JS, CARD_AC};
    CardMask mask{cards};
    HandBuilder builder;
    builder.Build(mask);

    std::vector<Hand> expectedPairs{
        Hand{CardMask{std::array{CARD_7D, CARD_7S}}, HandKind::PAIR},
    };
    std::vector<Hand> actualPairs = builder.GetHands(HandKind::PAIR);

    EXPECT_EQ(expectedPairs, actualPairs);
}

TEST(HandBuilder, Pair_Two)
{
    std::vector<Card> cards{CARD_2C, CARD_2H, CARD_9D, CARD_KS, CARD_AC, CARD_AS};
    CardMask mask{cards};
    HandBuilder builder;
    builder.Build(mask);

    std::vector<Hand> expectedPairs{
        Hand{CardMask{std::array{CARD_2C, CARD_2H}}, HandKind::PAIR},
        Hand{CardMask{std::array{CARD_AC, CARD_AS}}, HandKind::PAIR},
    };
    std::vector<Hand> actualPairs = builder.GetHands(HandKind::PAIR);

    EXPECT_TRUE(VectorsPermute(expectedPairs, actualPairs));
}

TEST(HandBuilder, Pair_FromTrips)
{
    std::vector<Card> cards{CARD_QC, CARD_QD, CARD_QS, CARD_4H};
    CardMask mask{cards};
    HandBuilder builder;
    builder.Build(mask);

    std::vector<Hand> expectedPairs{
        Hand{CardMask{std::array{CARD_QC, CARD_QD}}, HandKind::PAIR},
        Hand{CardMask{std::array{CARD_QC, CARD_QS}}, HandKind::PAIR},
        Hand{CardMask{std::array{CARD_QD, CARD_QS}}, HandKind::PAIR},
    };
    std::vector<Hand> actualPairs = builder.GetHands(HandKind::PAIR);

    EXPECT_TRUE(VectorsPermute(expectedPairs, actualPairs));
}

TEST(HandBuilder, Flush_None)
{
    std::vector<Card> cards{CARD_2H, CARD_5H, CARD_9H, CARD_KH, CARD_3S, CARD_7D, CARD_JC};
    CardMask mask{cards};
    HandBuilder builder;
    builder.Build(mask);

    EXPECT_TRUE(builder.GetHands(HandKind::FLUSH).empty());
}

TEST(HandBuilder, Flush_One)
{
    std::vector<Card> cards{CARD_2D, CARD_6D, CARD_8D, CARD_JD, CARD_KD, CARD_3S, CARD_AC};
    CardMask mask{cards};
    HandBuilder builder;
    builder.Build(mask);

    std::vector<Hand> expectedFlushes{
        Hand{CardMask{std::array{CARD_2D, CARD_6D, CARD_8D, CARD_JD, CARD_KD}}, HandKind::FLUSH},
    };
    std::vector<Hand> actualFlushes = builder.GetHands(HandKind::FLUSH);

    EXPECT_EQ(expectedFlushes, actualFlushes);
}

TEST(HandBuilder, Flush_Two)
{
    std::vector<Card> cards{CARD_2C, CARD_5C, CARD_8C, CARD_TC, CARD_KC, CARD_3S, CARD_6S, CARD_9S, CARD_QS, CARD_AS};
    CardMask mask{cards};
    HandBuilder builder;
    builder.Build(mask);

    std::vector<Hand> expectedFlushes{
        Hand{CardMask{std::array{CARD_2C, CARD_5C, CARD_8C, CARD_TC, CARD_KC}}, HandKind::FLUSH},
        Hand{CardMask{std::array{CARD_3S, CARD_6S, CARD_9S, CARD_QS, CARD_AS}}, HandKind::FLUSH},
    };
    std::vector<Hand> actualFlushes = builder.GetHands(HandKind::FLUSH);

    EXPECT_TRUE(VectorsPermute(expectedFlushes, actualFlushes));
}

TEST(HandBuilder, Flush_FromSixCards)
{
    std::vector<Card> cards{CARD_2H, CARD_4H, CARD_7H, CARD_9H, CARD_JH, CARD_AH, CARD_AS, CARD_KD};
    CardMask mask{cards};
    HandBuilder builder;
    builder.Build(mask);

    std::vector<Hand> expectedFlushes{
        Hand{CardMask{std::array{CARD_2H, CARD_4H, CARD_7H, CARD_9H, CARD_JH}}, HandKind::FLUSH},
        Hand{CardMask{std::array{CARD_2H, CARD_4H, CARD_7H, CARD_9H, CARD_AH}}, HandKind::FLUSH},
        Hand{CardMask{std::array{CARD_2H, CARD_4H, CARD_7H, CARD_JH, CARD_AH}}, HandKind::FLUSH},
        Hand{CardMask{std::array{CARD_2H, CARD_4H, CARD_9H, CARD_JH, CARD_AH}}, HandKind::FLUSH},
        Hand{CardMask{std::array{CARD_2H, CARD_7H, CARD_9H, CARD_JH, CARD_AH}}, HandKind::FLUSH},
        Hand{CardMask{std::array{CARD_4H, CARD_7H, CARD_9H, CARD_JH, CARD_AH}}, HandKind::FLUSH},
    };
    std::vector<Hand> actualFlushes = builder.GetHands(HandKind::FLUSH);

    EXPECT_TRUE(VectorsPermute(expectedFlushes, actualFlushes));
}

TEST(HandBuilder, Quads_None)
{
    std::vector<Card> cards{CARD_8C, CARD_8D, CARD_8H, CARD_9S, CARD_9C, CARD_KD};
    CardMask mask{cards};
    HandBuilder builder;
    builder.Build(mask);

    EXPECT_TRUE(builder.GetHands(HandKind::QUADS).empty());
}

TEST(HandBuilder, Quads_One)
{
    std::vector<Card> cards{CARD_8C, CARD_8D, CARD_8H, CARD_8S, CARD_9C, CARD_KD};
    CardMask mask{cards};
    HandBuilder builder;
    builder.Build(mask);

    std::vector<Hand> expectedQuads{
        Hand{CardMask{std::array{CARD_8C, CARD_8D, CARD_8H, CARD_8S}}, HandKind::QUADS},
    };
    std::vector<Hand> actualQuads = builder.GetHands(HandKind::QUADS);

    EXPECT_EQ(expectedQuads, actualQuads);
}

TEST(HandBuilder, Quads_Two)
{
    std::vector<Card> cards{CARD_2C, CARD_2D, CARD_2H, CARD_2S, CARD_AC, CARD_AD, CARD_AH, CARD_AS, CARD_7D};
    CardMask mask{cards};
    HandBuilder builder;
    builder.Build(mask);

    std::vector<Hand> expectedQuads{
        Hand{CardMask{std::array{CARD_2C, CARD_2D, CARD_2H, CARD_2S}}, HandKind::QUADS},
        Hand{CardMask{std::array{CARD_AC, CARD_AD, CARD_AH, CARD_AS}}, HandKind::QUADS},
    };
    std::vector<Hand> actualQuads = builder.GetHands(HandKind::QUADS);

    EXPECT_TRUE(VectorsPermute(expectedQuads, actualQuads));
}

TEST(HandBuilder, FullHouse_None)
{
    std::vector<Card> cards{CARD_8C, CARD_8D, CARD_8H, CARD_9S, CARD_JC, CARD_KD};
    CardMask mask{cards};
    HandBuilder builder;
    builder.Build(mask);

    EXPECT_TRUE(builder.GetHands(HandKind::FULL_HOUSE).empty());
}

TEST(HandBuilder, FullHouse_One)
{
    std::vector<Card> cards{CARD_8C, CARD_8D, CARD_8H, CARD_KS, CARD_KD, CARD_2C};
    CardMask mask{cards};
    HandBuilder builder;
    builder.Build(mask);

    std::vector<Hand> expectedFullHouses{
        Hand{CardMask{std::array{CARD_8C, CARD_8D, CARD_8H, CARD_KS, CARD_KD}}, HandKind::FULL_HOUSE},
    };
    std::vector<Hand> actualFullHouses = builder.GetHands(HandKind::FULL_HOUSE);

    EXPECT_EQ(expectedFullHouses, actualFullHouses);
}

TEST(HandBuilder, FullHouse_Two)
{
    std::vector<Card> cards{CARD_8C, CARD_8D, CARD_8H, CARD_KS, CARD_KD, CARD_2C, CARD_2S};
    CardMask mask{cards};
    HandBuilder builder;
    builder.Build(mask);

    std::vector<Hand> expectedFullHouses{
        Hand{CardMask{std::array{CARD_8C, CARD_8D, CARD_8H, CARD_KS, CARD_KD}}, HandKind::FULL_HOUSE},
        Hand{CardMask{std::array{CARD_8C, CARD_8D, CARD_8H, CARD_2C, CARD_2S}}, HandKind::FULL_HOUSE},
    };
    std::vector<Hand> actualFullHouses = builder.GetHands(HandKind::FULL_HOUSE);

    EXPECT_TRUE(VectorsPermute(expectedFullHouses, actualFullHouses));
}

TEST(HandBuilder, FullHouse_FromTwoTrips)
{
    std::vector<Card> cards{CARD_5C, CARD_5D, CARD_5S, CARD_QC, CARD_QD, CARD_QH};
    CardMask mask{cards};
    HandBuilder builder;
    builder.Build(mask);

    std::vector<Hand> expectedFullHouses{
        Hand{CardMask{std::array{CARD_5C, CARD_5D, CARD_5S, CARD_QC, CARD_QD}}, HandKind::FULL_HOUSE},
        Hand{CardMask{std::array{CARD_5C, CARD_5D, CARD_5S, CARD_QC, CARD_QH}}, HandKind::FULL_HOUSE},
        Hand{CardMask{std::array{CARD_5C, CARD_5D, CARD_5S, CARD_QD, CARD_QH}}, HandKind::FULL_HOUSE},
        Hand{CardMask{std::array{CARD_QC, CARD_QD, CARD_QH, CARD_5C, CARD_5D}}, HandKind::FULL_HOUSE},
        Hand{CardMask{std::array{CARD_QC, CARD_QD, CARD_QH, CARD_5C, CARD_5S}}, HandKind::FULL_HOUSE},
        Hand{CardMask{std::array{CARD_QC, CARD_QD, CARD_QH, CARD_5D, CARD_5S}}, HandKind::FULL_HOUSE},
    };
    std::vector<Hand> actualFullHouses = builder.GetHands(HandKind::FULL_HOUSE);

    EXPECT_TRUE(VectorsPermute(expectedFullHouses, actualFullHouses));
}

TEST(HandBuilder, FullHouse_FromQuads)
{
    std::vector<Card> cards{CARD_TC, CARD_TD, CARD_TH, CARD_TS, CARD_3C, CARD_3H};
    CardMask mask{cards};
    HandBuilder builder;
    builder.Build(mask);

    std::vector<Hand> expectedFullHouses{
        Hand{CardMask{std::array{CARD_TC, CARD_TD, CARD_TH, CARD_3C, CARD_3H}}, HandKind::FULL_HOUSE},
        Hand{CardMask{std::array{CARD_TC, CARD_TD, CARD_TS, CARD_3C, CARD_3H}}, HandKind::FULL_HOUSE},
        Hand{CardMask{std::array{CARD_TC, CARD_TH, CARD_TS, CARD_3C, CARD_3H}}, HandKind::FULL_HOUSE},
        Hand{CardMask{std::array{CARD_TD, CARD_TH, CARD_TS, CARD_3C, CARD_3H}}, HandKind::FULL_HOUSE},
    };
    std::vector<Hand> actualFullHouses = builder.GetHands(HandKind::FULL_HOUSE);

    EXPECT_TRUE(VectorsPermute(expectedFullHouses, actualFullHouses));
}

TEST(HandBuilder, StraightFlush_None)
{
    // Contains both a straight and a flush, but not from the same five cards
    std::vector<Card> cards{CARD_5H, CARD_6H, CARD_7H, CARD_8H, CARD_9C, CARD_KH};
    CardMask mask{cards};
    HandBuilder builder;
    builder.Build(mask);

    EXPECT_TRUE(builder.GetHands(HandKind::STRAIGHT_FLUSH).empty());
}

TEST(HandBuilder, StraightFlush_None_AcrossSuits)
{
    std::vector<Card> cards{
                 CARD_2D, CARD_2H,
                                   CARD_5S,
                                   CARD_6S,
        CARD_7C, CARD_7D, CARD_7H, CARD_7S,
                          CARD_9H, CARD_9S,
        CARD_TC,          CARD_TH,
        CARD_QC, CARD_QD,
                 CARD_KD,
                 CARD_AD, CARD_AH,
    };
    CardMask mask{cards};
    HandBuilder builder;
    builder.Build(mask);

    EXPECT_TRUE(builder.GetHands(HandKind::STRAIGHT_FLUSH).empty());
}

TEST(HandBuilder, StraightFlush_One)
{
    std::vector<Card> cards{CARD_5H, CARD_6H, CARD_7H, CARD_8H, CARD_9H, CARD_9C, CARD_KH};
    CardMask mask{cards};
    HandBuilder builder;
    builder.Build(mask);

    std::vector<Hand> expectedStraightFlushes{
        Hand{CardMask{std::array{CARD_5H, CARD_6H, CARD_7H, CARD_8H, CARD_9H}}, HandKind::STRAIGHT_FLUSH},
    };
    std::vector<Hand> actualStraightFlushes = builder.GetHands(HandKind::STRAIGHT_FLUSH);

    EXPECT_EQ(expectedStraightFlushes, actualStraightFlushes);
}

TEST(HandBuilder, StraightFlush_Two)
{
    std::vector<Card> cards{CARD_4C, CARD_5C, CARD_6C, CARD_7C, CARD_8C, CARD_9S, CARD_TS, CARD_JS, CARD_QS, CARD_KS};
    CardMask mask{cards};
    HandBuilder builder;
    builder.Build(mask);

    std::vector<Hand> expectedStraightFlushes{
        Hand{CardMask{std::array{CARD_4C, CARD_5C, CARD_6C, CARD_7C, CARD_8C}}, HandKind::STRAIGHT_FLUSH},
        Hand{CardMask{std::array{CARD_9S, CARD_TS, CARD_JS, CARD_QS, CARD_KS}}, HandKind::STRAIGHT_FLUSH},
    };
    std::vector<Hand> actualStraightFlushes = builder.GetHands(HandKind::STRAIGHT_FLUSH);

    EXPECT_TRUE(VectorsPermute(expectedStraightFlushes, actualStraightFlushes));
}

TEST(HandBuilder, StraightFlush_Wheel)
{
    std::vector<Card> cards{CARD_AD, CARD_2D, CARD_3D, CARD_4D, CARD_5D, CARD_AS, CARD_3C};
    CardMask mask{cards};
    HandBuilder builder;
    builder.Build(mask);

    std::vector<Hand> expectedStraightFlushes{
        Hand{CardMask{std::array{CARD_AD, CARD_2D, CARD_3D, CARD_4D, CARD_5D}}, HandKind::STRAIGHT_FLUSH},
    };
    std::vector<Hand> actualStraightFlushes = builder.GetHands(HandKind::STRAIGHT_FLUSH);

    EXPECT_EQ(expectedStraightFlushes, actualStraightFlushes);
}

TEST(HandBuilder, StraightFlush_Broadway)
{
    std::vector<Card> cards{CARD_TS, CARD_JS, CARD_QS, CARD_KS, CARD_AS, CARD_AH, CARD_QD};
    CardMask mask{cards};
    HandBuilder builder;
    builder.Build(mask);

    std::vector<Hand> expectedStraightFlushes{
        Hand{CardMask{std::array{CARD_TS, CARD_JS, CARD_QS, CARD_KS, CARD_AS}}, HandKind::STRAIGHT_FLUSH},
    };
    std::vector<Hand> actualStraightFlushes = builder.GetHands(HandKind::STRAIGHT_FLUSH);

    EXPECT_EQ(expectedStraightFlushes, actualStraightFlushes);
}

TEST(HandBuilder, StraightFlush_Overlapping)
{
    std::vector<Card> cards{CARD_4C, CARD_5C, CARD_6C, CARD_7C, CARD_8C, CARD_9C, CARD_TC, CARD_TD};
    CardMask mask{cards};
    HandBuilder builder;
    builder.Build(mask);

    std::vector<Hand> expectedStraightFlushes{
        Hand{CardMask{std::array{CARD_4C, CARD_5C, CARD_6C, CARD_7C, CARD_8C}}, HandKind::STRAIGHT_FLUSH},
        Hand{CardMask{std::array{CARD_5C, CARD_6C, CARD_7C, CARD_8C, CARD_9C}}, HandKind::STRAIGHT_FLUSH},
        Hand{CardMask{std::array{CARD_6C, CARD_7C, CARD_8C, CARD_9C, CARD_TC}}, HandKind::STRAIGHT_FLUSH},
    };
    std::vector<Hand> actualStraightFlushes = builder.GetHands(HandKind::STRAIGHT_FLUSH);

    EXPECT_TRUE(VectorsPermute(expectedStraightFlushes, actualStraightFlushes));
}

TEST(HandBuilder, WithJoker_None)
{
    CardMask mask{std::array{CARD_5H, CARD_6H, CARD_7H, CARD_8H, CARD_KC, CARD_KD, CARD_KH}};
    HandBuilder builder;
    builder.Build(mask);

    EXPECT_TRUE(builder.GetHandsWithJoker(HandKind::TRIPS).empty());
    EXPECT_TRUE(builder.GetHandsWithJoker(HandKind::QUADS).empty());
    EXPECT_TRUE(builder.GetHandsWithJoker(HandKind::STRAIGHT_FLUSH).empty());
}

TEST(HandBuilder, WithJoker_ClearedByNextBuild)
{
    CardMask mask{std::array{CARD_KC, CARD_KH}};
    HandBuilder builder;
    builder.Build(mask.Union(CardMask::Jokers(1)));
    ASSERT_FALSE(builder.GetHandsWithJoker(HandKind::TRIPS).empty());

    builder.Build(mask);
    EXPECT_TRUE(builder.GetHandsWithJoker(HandKind::TRIPS).empty());
}

TEST(HandBuilder, TripsWithJoker_TwoJokers)
{
    CardMask mask{std::array{CARD_KH}};
    HandBuilder builder;
    builder.Build(mask.Union(CardMask::Jokers(2)));

    std::vector<Hand> expectedTrips{
        Hand{CardMask{std::array{CARD_KC, CARD_KD, CARD_KH}}, HandKind::TRIPS},
    };

    EXPECT_EQ(expectedTrips, builder.GetHandsWithJoker(HandKind::TRIPS));
}

TEST(HandBuilder, QuadsWithJoker_TwoJokers)
{
    CardMask mask{std::array{CARD_7C, CARD_7D, CARD_9C, CARD_9H, CARD_9S, CARD_KH}};
    HandBuilder builder;
    builder.Build(mask.Union(CardMask::Jokers(2)));

    std::vector<Hand> expectedQuads{
        Hand{CardMask{std::array{CARD_7C, CARD_7D, CARD_7H, CARD_7S}}, HandKind::QUADS},
        Hand{CardMask{std::array{CARD_9C, CARD_9D, CARD_9H, CARD_9S}}, HandKind::QUADS},
    };

    EXPECT_TRUE(VectorsPermute(expectedQuads, builder.GetHandsWithJoker(HandKind::QUADS)));
}

TEST(HandBuilder, StraightFlushWithJoker_TwoJokers)
{
    CardMask mask{std::array{CARD_5H, CARD_6H, CARD_9H, CARD_KC}};
    HandBuilder builder;
    builder.Build(mask.Union(CardMask::Jokers(2)));

    std::vector<Hand> expectedStraightFlushes{
        Hand{CardMask{std::array{CARD_5H, CARD_6H, CARD_7H, CARD_8H, CARD_9H}}, HandKind::STRAIGHT_FLUSH},
    };

    EXPECT_EQ(expectedStraightFlushes, builder.GetHandsWithJoker(HandKind::STRAIGHT_FLUSH));
}

TEST(HandBuilder, TripsWithJoker_One)
{
    CardMask mask{std::array{CARD_2C, CARD_5D, CARD_KC, CARD_KH}};
    HandBuilder builder;
    builder.Build(mask.Union(CardMask::Jokers(1)));

    std::vector<Hand> expectedTrips{
        Hand{CardMask{std::array{CARD_KC, CARD_KD, CARD_KH}}, HandKind::TRIPS},
    };

    EXPECT_EQ(expectedTrips, builder.GetHandsWithJoker(HandKind::TRIPS));
    EXPECT_TRUE(builder.GetHands(HandKind::TRIPS).empty());
}

TEST(HandBuilder, QuadsWithJoker_One)
{
    CardMask mask{std::array{CARD_2C, CARD_2D, CARD_7C, CARD_7D, CARD_7S}};
    HandBuilder builder;
    CardMask secondJoker = CardMask::Jokers(2).Subtract(CardMask::Jokers(1));
    builder.Build(mask.Union(secondJoker));

    std::vector<Hand> expectedQuads{
        Hand{CardMask{std::array{CARD_7C, CARD_7D, CARD_7H, CARD_7S}}, HandKind::QUADS},
    };

    EXPECT_EQ(expectedQuads, builder.GetHandsWithJoker(HandKind::QUADS));
    EXPECT_TRUE(builder.GetHands(HandKind::QUADS).empty());
}

TEST(HandBuilder, StraightFlushWithJoker_None)
{
    CardMask mask{std::array{CARD_5H, CARD_6H, CARD_7H, CARD_8C, CARD_TH}};
    HandBuilder builder;
    builder.Build(mask.Union(CardMask::Jokers(1)));

    EXPECT_TRUE(builder.GetHandsWithJoker(HandKind::STRAIGHT_FLUSH).empty());
}

TEST(HandBuilder, StraightFlushWithJoker_One)
{
    CardMask mask{std::array{CARD_5H, CARD_6H, CARD_8H, CARD_9H, CARD_KC}};
    HandBuilder builder;
    builder.Build(mask.Union(CardMask::Jokers(1)));

    std::vector<Hand> expectedStraightFlushes{
        Hand{CardMask{std::array{CARD_5H, CARD_6H, CARD_7H, CARD_8H, CARD_9H}}, HandKind::STRAIGHT_FLUSH},
    };

    EXPECT_EQ(expectedStraightFlushes, builder.GetHandsWithJoker(HandKind::STRAIGHT_FLUSH));
    EXPECT_TRUE(builder.GetHands(HandKind::STRAIGHT_FLUSH).empty());
}

TEST(HandBuilder, StraightFlushWithJoker_Two)
{
    CardMask mask{std::array{CARD_5S, CARD_6S, CARD_7S, CARD_8S}};
    HandBuilder builder;
    builder.Build(mask.Union(CardMask::Jokers(1)));

    std::vector<Hand> expectedStraightFlushes{
        Hand{CardMask{std::array{CARD_4S, CARD_5S, CARD_6S, CARD_7S, CARD_8S}}, HandKind::STRAIGHT_FLUSH},
        Hand{CardMask{std::array{CARD_5S, CARD_6S, CARD_7S, CARD_8S, CARD_9S}}, HandKind::STRAIGHT_FLUSH},
    };

    EXPECT_TRUE(VectorsPermute(expectedStraightFlushes, builder.GetHandsWithJoker(HandKind::STRAIGHT_FLUSH)));
}

TEST(HandBuilder, StraightFlushWithJoker_Wheel)
{
    CardMask mask{std::array{CARD_AD, CARD_2D, CARD_3D, CARD_5D}};
    HandBuilder builder;
    builder.Build(mask.Union(CardMask::Jokers(1)));

    std::vector<Hand> expectedStraightFlushes{
        Hand{CardMask{std::array{CARD_AD, CARD_2D, CARD_3D, CARD_4D, CARD_5D}}, HandKind::STRAIGHT_FLUSH},
    };

    EXPECT_EQ(expectedStraightFlushes, builder.GetHandsWithJoker(HandKind::STRAIGHT_FLUSH));
}
}
