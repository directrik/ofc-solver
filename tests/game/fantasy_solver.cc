#include <gtest/gtest.h>
#include <algorithm>

#include "tests/util.h"
#include "game/fantasy_solver.h"

namespace OFC::Tests
{
using namespace Game;

static bool IsValidSolution(CardMask cards, std::span<Hand const> solution)
{
    HandBuilder builder;
    builder.Build(cards);
    for (Hand const & hand : solution)
    {
        if (!std::ranges::contains(builder.GetHands(hand.mKind), hand)
            && !std::ranges::contains(builder.GetHandsWithJoker(hand.mKind), hand))
        {
            return false;
        }
    }

    if (solution.size() == 1)
    {
        return solution[0].mKind == HandKind::STRAIGHT_FLUSH || solution[0].mKind == HandKind::QUADS;
    }
    if (solution.size() != 3)
    {
        return false;
    }

    Hand const & top = solution[0];
    Hand const & middle = solution[1];
    Hand const & bottom = solution[2];
    return top.mKind == HandKind::TRIPS
        && !top.mCardMask.Overlaps(middle.mCardMask)
        && !top.mCardMask.Overlaps(bottom.mCardMask)
        && !middle.mCardMask.Overlaps(bottom.mCardMask)
        && middle.BeatsOrTies(top)
        && bottom.BeatsOrTies(middle);
}

TEST(FantasySolver, Thirteen_Solvable_StraightAndFlush)
{
    std::vector<Card> cards{
        CARD_2C, CARD_2D, CARD_2H,
                                   CARD_4S,
        CARD_5C,
                 CARD_6D,
                          CARD_7H,
                                   CARD_8S,
        CARD_9C,
                                   CARD_TS,
                                   CARD_JS,
                                   CARD_KS,
                                   CARD_AS,
    };
    FantasySolver solver;

    auto const solution = solver.Solve(CardMask{cards});
    ASSERT_TRUE(solution.has_value());
    EXPECT_TRUE(IsValidSolution(CardMask{cards}, *solution));
}

TEST(FantasySolver, Thirteen_Solvable_ThreeTrips)
{
    std::vector<Card> cards{
        CARD_3C, CARD_3D, CARD_3H,
        CARD_5C,
                          CARD_6H,
                 CARD_8D, CARD_8H, CARD_8S,
        CARD_JC, CARD_JD,          CARD_JS,
                                   CARD_KS,
                 CARD_AD,
    };
    FantasySolver solver;

    auto const solution = solver.Solve(CardMask{cards});
    ASSERT_TRUE(solution.has_value());
    EXPECT_TRUE(IsValidSolution(CardMask{cards}, *solution));
}

TEST(FantasySolver, Thirteen_Solvable_Quads)
{
    std::vector<Card> cards{
        CARD_2C,
                 CARD_3D,
                          CARD_4H,
        CARD_7C, CARD_7D, CARD_7H, CARD_7S,
                                   CARD_9S,
        CARD_JC, CARD_JD,
                          CARD_KH, CARD_KS,
        CARD_AC,
    };
    FantasySolver solver;

    auto const solution = solver.Solve(CardMask{cards});
    ASSERT_TRUE(solution.has_value());
    EXPECT_TRUE(IsValidSolution(CardMask{cards}, *solution));
}

TEST(FantasySolver, Thirteen_Solvable_StraightFlush)
{
    std::vector<Card> cards{
        CARD_2C, CARD_2D,
                                   CARD_4S,
                          CARD_5H,
                          CARD_6H,
                          CARD_7H,
                          CARD_8H,
                          CARD_9H,
        CARD_JC, CARD_JD,
                                   CARD_KS,
        CARD_AC, CARD_AD,
    };
    FantasySolver solver;

    auto const solution = solver.Solve(CardMask{cards});
    ASSERT_TRUE(solution.has_value());
    EXPECT_TRUE(IsValidSolution(CardMask{cards}, *solution));
}

TEST(FantasySolver, Thirteen_Unsolvable_NoTrips)
{
    std::vector<Card> cards{
                                   CARD_2S,
        CARD_5C,                   CARD_5S,
                 CARD_6D,
                          CARD_7H,
                 CARD_8D,          CARD_8S,
        CARD_9C,
                 CARD_JD,          CARD_JS,
                          CARD_QH,
                                   CARD_KS,
        CARD_AC,
    };
    FantasySolver solver;

    EXPECT_FALSE(solver.Solve(CardMask{cards}).has_value());
}

TEST(FantasySolver, Thirteen_Unsolvable_TwoTrips)
{
    std::vector<Card> cards{
        CARD_2C,
                                   CARD_3S,
        CARD_4C, CARD_4D, CARD_4H,
                 CARD_6D,
                                   CARD_7S,
                 CARD_9D, CARD_9H, CARD_9S,
        CARD_JC,
                          CARD_QH,
                                   CARD_KS,
    };
    FantasySolver solver;

    EXPECT_FALSE(solver.Solve(CardMask{cards}).has_value());
}

TEST(FantasySolver, Thirteen_Unsolvable_FlushNeedsTripsCard)
{
    std::vector<Card> cards{
        CARD_2C, CARD_2D, CARD_2H,
                          CARD_5H,
        CARD_6C,
                 CARD_7D,
                                   CARD_8S,
        CARD_9C,          CARD_9H,
                 CARD_TD,
                          CARD_JH,
                          CARD_KH,
                                   CARD_AS,
    };
    FantasySolver solver;

    EXPECT_FALSE(solver.Solve(CardMask{cards}).has_value());
}

TEST(FantasySolver, Fifteen_Solvable_TwoFlushes)
{
    std::vector<Card> cards{
                                   CARD_2S,
        CARD_3C,
        CARD_4C, CARD_4D, CARD_4H,
                 CARD_5D,
                                   CARD_6S,
        CARD_7C,
        CARD_8C,
                                   CARD_9S,
        CARD_TC,
                                   CARD_JS,
        CARD_QC,
                                   CARD_KS,
                          CARD_AH,
    };
    FantasySolver solver;

    auto const solution = solver.Solve(CardMask{cards});
    ASSERT_TRUE(solution.has_value());
    EXPECT_TRUE(IsValidSolution(CardMask{cards}, *solution));
}

TEST(FantasySolver, Fifteen_Solvable_FlushAndFullHouse)
{
    std::vector<Card> cards{
        CARD_3C, CARD_3D,          CARD_3S,
                                   CARD_5S,
                          CARD_6H,
                          CARD_8H,
        CARD_9C, CARD_9D,          CARD_9S,
                          CARD_TH,
        CARD_JC,
                          CARD_QH,
        CARD_KC, CARD_KD,
                          CARD_AH,
    };
    FantasySolver solver;

    auto const solution = solver.Solve(CardMask{cards});
    ASSERT_TRUE(solution.has_value());
    EXPECT_TRUE(IsValidSolution(CardMask{cards}, *solution));
}

TEST(FantasySolver, Fifteen_Unsolvable_TwoTrips)
{
    std::vector<Card> cards{
        CARD_2C,
                                   CARD_3S,
                          CARD_4H,
        CARD_5C, CARD_5D, CARD_5H,
                 CARD_7D,
                                   CARD_8S,
        CARD_9C,
        CARD_JC,
                 CARD_QD, CARD_QH, CARD_QS,
                          CARD_KH, CARD_KS,
    };
    FantasySolver solver;

    EXPECT_FALSE(solver.Solve(CardMask{cards}).has_value());
}

TEST(FantasySolver, Seventeen_Solvable_TwoStraights)
{
    std::vector<Card> cards{
        CARD_2C, CARD_2D, CARD_2H,
        CARD_3C,
                 CARD_4D,          CARD_4S,
                          CARD_5H,
                                   CARD_6S,
        CARD_7C,
                          CARD_8H,
                 CARD_9D,
                          CARD_TH,
                 CARD_JD,          CARD_JS,
        CARD_QC,
                 CARD_KD,          CARD_KS,
    };
    FantasySolver solver;

    auto const solution = solver.Solve(CardMask{cards});
    ASSERT_TRUE(solution.has_value());
    EXPECT_TRUE(IsValidSolution(CardMask{cards}, *solution));
}

TEST(FantasySolver, Seventeen_Solvable_ThreeTrips)
{
    std::vector<Card> cards{
        CARD_2C,
                          CARD_3H,
        CARD_4C, CARD_4D,          CARD_4S,
                                   CARD_5S,
                 CARD_7D, CARD_7H, CARD_7S,
        CARD_9C,
        CARD_TC, CARD_TD, CARD_TH,
                 CARD_JD,
                                   CARD_QS,
                          CARD_KH,
        CARD_AC,
    };
    FantasySolver solver;

    auto const solution = solver.Solve(CardMask{cards});
    ASSERT_TRUE(solution.has_value());
    EXPECT_TRUE(IsValidSolution(CardMask{cards}, *solution));
}

TEST(FantasySolver, Seventeen_Unsolvable_NoTrips)
{
    std::vector<Card> cards{
        CARD_2C, CARD_2D,
                          CARD_3H, CARD_3S,
        CARD_5C,          CARD_5H,
                 CARD_6D,
                                   CARD_7S,
        CARD_8C,
                 CARD_9D, CARD_9H,
                                   CARD_TS,
        CARD_JC, CARD_JD,
                          CARD_QH,
                                   CARD_KS,
        CARD_AC,
    };
    FantasySolver solver;

    EXPECT_FALSE(solver.Solve(CardMask{cards}).has_value());
}

TEST(FantasySolver, OneJoker_Solvable_Quads)
{
    std::vector<Card> cards{
        CARD_2C,
                                   CARD_3S,
        CARD_4C, CARD_4D, CARD_4H,
                 CARD_6D,
                                   CARD_7S,
                 CARD_9D, CARD_9H, CARD_9S,
        CARD_JC,
                          CARD_QH,
                                   CARD_KS,
    };
    CardMask mask = CardMask{cards}.Union(CardMask::Jokers(1));
    FantasySolver solver;

    auto const solution = solver.Solve(mask);
    ASSERT_TRUE(solution.has_value());
    EXPECT_TRUE(IsValidSolution(mask, *solution));
    EXPECT_EQ(HandKind::QUADS, solution->front().mKind);
}

TEST(FantasySolver, OneJoker_Solvable_StraightFlush)
{
    std::vector<Card> cards{
        CARD_2C,
                                   CARD_4S,
                          CARD_5H,
                          CARD_6H,
                          CARD_8H,
                          CARD_9H,
        CARD_TC,
                 CARD_JD,
                                   CARD_QS,
        CARD_KC, CARD_KD,
        CARD_AC, CARD_AD,
    };
    CardMask mask = CardMask{cards}.Union(CardMask::Jokers(1));
    FantasySolver solver;

    auto const solution = solver.Solve(mask);
    ASSERT_TRUE(solution.has_value());
    EXPECT_TRUE(IsValidSolution(mask, *solution));
    EXPECT_EQ(HandKind::STRAIGHT_FLUSH, solution->front().mKind);
}

TEST(FantasySolver, OneJoker_Solvable_PairAndTwoStraights)
{
    std::vector<Card> cards{
        CARD_2C, CARD_2D,
        CARD_3C,
                 CARD_4D,
                          CARD_5H,
                                   CARD_6S,
        CARD_7C,
                 CARD_9D,
                          CARD_TH,
                                   CARD_JS,
        CARD_QC,
                 CARD_KD,
                                   CARD_AS,
    };
    CardMask mask = CardMask{cards}.Union(CardMask::Jokers(1));
    FantasySolver solver;

    EXPECT_FALSE(solver.Solve(CardMask{cards}).has_value());

    auto const solution = solver.Solve(mask);
    ASSERT_TRUE(solution.has_value());
    EXPECT_TRUE(IsValidSolution(mask, *solution));
}

TEST(FantasySolver, OneJoker_Unsolvable)
{
    std::vector<Card> cards{
                                   CARD_2S,
        CARD_5C,                   CARD_5S,
                 CARD_6D,
                          CARD_7H,
                 CARD_8D,          CARD_8S,
        CARD_9C,
                 CARD_JD,          CARD_JS,
                          CARD_QH,
                                   CARD_KS,
        CARD_AC,
    };
    FantasySolver solver;

    EXPECT_FALSE(solver.Solve(CardMask{cards}.Union(CardMask::Jokers(1))).has_value());
}

TEST(FantasySolver, TwoJokers_Solvable)
{
    std::vector<Card> cards{
        CARD_2C, CARD_2D,
                          CARD_4H,
                                   CARD_5S,
        CARD_7C,
                 CARD_8D,
                          CARD_9H,
                                   CARD_JS,
        CARD_QC,
                 CARD_KD,
        CARD_AC,          CARD_AH,
    };
    CardMask jokers = CardMask::Jokers(2);
    CardMask mask = CardMask{cards}.Union(jokers);
    FantasySolver solver;

    auto const solution = solver.Solve(mask);
    ASSERT_TRUE(solution.has_value());
    EXPECT_TRUE(IsValidSolution(mask, *solution));
}

TEST(FantasySolver, TwoJokers_Fourteen_Solvable_NoPair)
{
    std::vector<Card> cards{
        CARD_2C,
                 CARD_3D,
                          CARD_4H,
                                   CARD_5S,
        CARD_6C,
                 CARD_8D,
                          CARD_9H,
                                   CARD_TS,
        CARD_JC,
                 CARD_QD,
                          CARD_KH,
                                   CARD_AS,
    };
    CardMask jokers = CardMask::Jokers(2);
    CardMask mask = CardMask{cards}.Union(jokers);
    FantasySolver solver;

    auto const solution = solver.Solve(mask);
    ASSERT_TRUE(solution.has_value());
    EXPECT_EQ(3, solution->size());
    EXPECT_TRUE(IsValidSolution(mask, *solution));
}

TEST(FantasySolver, TwoJokers_Fourteen_Unsolvable_MissingFive)
{
    std::vector<Card> cards{
        CARD_2C,
                 CARD_3D,
                          CARD_4H,
                                   CARD_6S,
        CARD_7C,
                 CARD_8D,
                          CARD_9H,
                                   CARD_TS,
        CARD_JC,
                 CARD_QD,
                          CARD_KH,
                                   CARD_AS,
    };
    CardMask jokers = CardMask::Jokers(2);
    CardMask mask = CardMask{cards}.Union(jokers);
    FantasySolver solver;

    EXPECT_FALSE(solver.Solve(mask).has_value());
}

TEST(FantasySolver, Seventeen_Unsolvable_TripsAndOneFlush)
{
    std::vector<Card> cards{
                 CARD_2D,          CARD_2S,
                          CARD_3H, CARD_3S,
                                   CARD_5S,
        CARD_6C, CARD_6D, CARD_6H,
        CARD_8C,                   CARD_8S,
                 CARD_9D,          CARD_9S,
                                   CARD_JS,
        CARD_QC, CARD_QD,
                                   CARD_KS,
                          CARD_AH,
    };
    FantasySolver solver;

    EXPECT_FALSE(solver.Solve(CardMask{cards}).has_value());
}
}
