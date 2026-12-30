#include <gtest/gtest.h>

#include <algorithm>
#include <random>
#include <vector>

#include "tests/util.h"
#include "simulation/deck_sampler.h"

namespace OFC::Tests
{
using namespace Game;
using namespace Simulation;

TEST(DeckSampler, Seventeen)
{
    std::mt19937_64 rng{42};
    DeckSampler sampler{17, 0, rng};

    CardMask sample1 = sampler.Sample();
    EXPECT_EQ(17, sample1.Count());

    CardMask sample2 = sampler.Sample();
    EXPECT_EQ(17, sample2.Count());

    EXPECT_FALSE(sample1 == sample2);
}

TEST(DeckSampler, FullDeck_NoJokers)
{
    std::mt19937_64 rng{42};
    DeckSampler sampler{52, 0, rng};
    CardMask sample = sampler.Sample();

    EXPECT_EQ(52, sample.Count());
    EXPECT_TRUE(sample.JokerMask().Empty());
}

TEST(DeckSampler, FullDeck_OneJoker)
{
    std::mt19937_64 rng{42};
    DeckSampler sampler{53, 1, rng};
    CardMask sample = sampler.Sample();

    EXPECT_EQ(53, sample.Count());
    EXPECT_EQ(1, sample.JokerMask().Count());
}

TEST(DeckSampler, FullDeck_TwoJokers)
{
    std::mt19937_64 rng{42};
    DeckSampler sampler{54, 2, rng};
    CardMask sample = sampler.Sample();

    EXPECT_EQ(54, sample.Count());
    EXPECT_EQ(2, sample.JokerMask().Count());
}
}
