#pragma once

#include "game/card_mask.h"

namespace OFC::Simulation
{
class DeckSampler
{
public:

    DeckSampler(uint32_t numCards, uint32_t numJokers, std::mt19937_64 & rng) : mNumCards{numCards}, mDeckSize{52 + numJokers}, mRng{rng}
    {
        ASSERT(numJokers <= 2, "numJokers={} is more than 2", numJokers);
        ASSERT(numCards <= mDeckSize, "numCards={} is larger than the deck", numCards);
    }

    Game::CardMask Sample() const
    {
        Game::CardMask out;
        for (uint32_t i = mDeckSize - mNumCards; i < mDeckSize; ++i)
        {
            std::uniform_int_distribution<uint32_t> dist(0, i);
            uint32_t pos = dist(mRng);

            Game::CardMask card = Game::CardMask{1UL << pos};
            if (out.Overlaps(card))
            {
                out.UnionInPlace(Game::CardMask{1UL << i});
            }
            else
            {
                out.UnionInPlace(card);
            }
        }
        return out;
    }

private:
    uint32_t mNumCards;
    uint32_t mDeckSize;
    std::mt19937_64 & mRng;
};
}
