#pragma once

#include <cstdint>
#include <tuple>
#include <utility>

#include "game/types.h"
#include "game/card_mask.h"

namespace OFC::Game
{
struct Hand
{
    CardMask mCardMask;
    HandKind mKind;

    Hand(CardMask cards, HandKind kind) : mCardMask{cards}, mKind{kind}, mStrength{Strength(cards, kind)}
    {
    }

    bool operator==(Hand const &) const = default;

    bool BeatsOrTies(Hand const & other) const
    {
        return std::tie(mKind, mStrength) >= std::tie(other.mKind, other.mStrength);
    }

private:
    static uint64_t Strength(CardMask cards, HandKind kind)
    {
        uint64_t const high = std::to_underlying(cards.HighestRank());
        uint64_t const low = std::to_underlying(cards.LowestRank());

        switch (kind)
        {
        case HandKind::PAIR:
        case HandKind::TRIPS:
        case HandKind::QUADS:
            return high;
        case HandKind::STRAIGHT:
        case HandKind::STRAIGHT_FLUSH:
        {
            bool const isWheel = cards.HighestRank() == Rank::ACE && cards.LowestRank() == Rank::TWO;
            return isWheel ? std::to_underlying(Rank::FIVE) : high;
        }
        case HandKind::FLUSH:
        {
            uint64_t strength = 0;
            for (CardMask const card : cards.Iter())
            {
                strength |= 1UL << std::to_underlying(card.HighestRank());
            }
            return strength;
        }
        case HandKind::FULL_HOUSE:
        {
            bool const highIsTrips = cards.RankMask(cards.HighestRank()).Count() == 3;
            uint64_t const trips = highIsTrips ? high : low;
            uint64_t const pair = highIsTrips ? low : high;
            return trips * NUM_RANKS + pair;
        }
        case HandKind::TWO_PAIR:
        case HandKind::HIGH_CARD:
            DIE("unsupported");
        }
        DIE_ENUM(kind);
    }

private:
    uint64_t mStrength;
};
}
