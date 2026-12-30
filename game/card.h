#pragma once

#include <bit>
#include <compare>
#include <cstdint>
#include <format>
#include <string>
#include <utility>

#include "game/types.h"

namespace OFC::Game
{
struct Card
{
    Rank mRank;
    Suit mSuit;

    bool operator==(Card const &) const = default;

    std::weak_ordering operator <=>(Card const & other) const
    {
        return std::to_underlying(this->mRank) <=> std::to_underlying(other.mRank);
    }

    std::string ToString() const
    {
        return std::format("{}{}", Game::ToString(mRank), Game::ToString(mSuit));
    }
};
}
