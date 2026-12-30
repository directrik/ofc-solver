#pragma once

#include <bit>
#include <cstdint>
#include <ranges>
#include <span>
#include <utility>
#include <vector>

#include "common/bit_iteration.h"
#include "game/types.h"
#include "game/card.h"

namespace OFC::Game
{
class CardMask
{
public:
    constexpr CardMask() : mMask{0}
    {
    }

    constexpr CardMask(uint64_t mask) : mMask{mask}
    {
    }

    CardMask(std::span<const Card> cards) : CardMask()
    {
        for (auto const card : cards)
        {
            CardMask const mask = FromCard(card);
            ASSERT(!Overlaps(mask), "duplicate cards detected, first={}", card.ToString());
            UnionInPlace(mask);
        }
    }

    bool operator==(CardMask const & other) const = default;

    static CardMask FromCard(Card c)
    {
        uint64_t pos = 4 * std::to_underlying(c.mRank) + std::to_underlying(c.mSuit);
        return CardMask{1UL << pos};
    }

    Card ToCard() const
    {
        ASSERT(Count() == 1, "mask is not one card");
        ASSERT(JokerMask().Empty(), "joker has no card");
        uint64_t pos = std::countr_zero(mMask);
        return Card{static_cast<Rank>(pos / 4), static_cast<Suit>(pos % 4)};
    }

    std::vector<Card> ToCards() const
    {
        return Iter() | std::views::transform(&CardMask::ToCard) | std::ranges::to<std::vector>();
    }

    CardMask RankMask(Rank r) const
    {
        return CardMask{mMask & (0xFUL << (4UL * std::to_underlying(r)))};
    }

    CardMask SuitMask(Suit s) const
    {
        return CardMask{mMask & (0x1111111111111UL << std::to_underlying(s))};
    }

    CardMask JokerMask() const
    {
        return CardMask{mMask & (FIRST_JOKER | SECOND_JOKER)};
    }

    static CardMask Jokers(uint32_t numJokers)
    {
        ASSERT(numJokers <= 2, "at most two jokers supported");
        CardMask out;
        if (numJokers >= 1)
        {
            out.UnionInPlace(FIRST_JOKER);
        }
        if (numJokers == 2)
        {
            out.UnionInPlace(SECOND_JOKER);
        }
        return out;
    }

    [[nodiscard]] CardMask Union(CardMask other) const
    {
        ASSERT(!this->Overlaps(other), "masks overlap!");
        return CardMask{mMask | other.mMask};
    }

    [[nodiscard]] CardMask Subtract(CardMask other) const
    {
        return CardMask{mMask & ~other.mMask};
    }

    void UnionInPlace(CardMask other)
    {
        ASSERT(!this->Overlaps(other), "masks overlap!");
        mMask |= other.mMask;
    }

    bool Overlaps(CardMask other) const
    {
        return (mMask & other.mMask) != 0;
    }

    size_t Count() const
    {
        return std::popcount(mMask);
    }

    bool Empty() const
    {
        return Count() == 0;
    }

    void Clear(this CardMask & self)
    {
        self = CardMask();
    }

    Common::BitView<Common::BitIterator<CardMask>> Iter() const
    {
        return Common::BitView{Common::BitIterator<CardMask>{mMask}};
    }

    Common::BitView<Common::BitCombinationIterator<CardMask>> Combinations(uint32_t k) const
    {
        return Common::BitView{Common::BitCombinationIterator<CardMask>{mMask, k}};
    }

    Rank HighestRank() const
    {
        return static_cast<Rank>((std::bit_width(WithoutJokers()) - 1) / 4);
    }

    Rank LowestRank() const
    {
        return static_cast<Rank>(std::countr_zero(WithoutJokers()) / 4);
    }

private:
    static constexpr uint64_t FIRST_JOKER = 1UL << 52;
    static constexpr uint64_t SECOND_JOKER = 1UL << 53;

    uint64_t WithoutJokers() const
    {
        return mMask & ~(FIRST_JOKER | SECOND_JOKER);
    }

    uint64_t mMask;
};
}

