#pragma once

#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <ranges>
#include <utility>
#include <vector>

#include "game/types.h"
#include "game/card.h"
#include "game/card_mask.h"
#include "game/hand.h"

namespace OFC::Game
{
class HandBuilder
{
public:
    HandBuilder() : mIsBuilt{false}
    {
    }

    void Build(CardMask dealt)
    {
        CardMask const jokers = dealt.JokerMask();
        ASSERT(jokers.Count() <= 2, "at most two jokers supported");
        CardMask const mask = dealt.Subtract(jokers);

        for (auto & hands : mHands)
        {
            hands.clear();
        }
        for (auto & hands : mHandsWithJoker)
        {
            hands.clear();
        }

        BuildKRanks(mask, 2, HandKind::PAIR, mHands[Index(HandKind::PAIR)]);
        BuildKRanks(mask, 3, HandKind::TRIPS, mHands[Index(HandKind::TRIPS)]);
        BuildKRanks(mask, 4, HandKind::QUADS, mHands[Index(HandKind::QUADS)]);
        BuildStraight(mask, mHands[Index(HandKind::STRAIGHT)]);
        BuildFlush(mask, mHands[Index(HandKind::FLUSH)]);
        BuildFullHouse(mHands[Index(HandKind::TRIPS)], mHands[Index(HandKind::PAIR)], mHands[Index(HandKind::FULL_HOUSE)]);
        BuildStraightFlush(mask, mHands[Index(HandKind::STRAIGHT_FLUSH)]);

        if (!jokers.Empty())
        {
            BuildTripsWithJoker(mask, jokers.Count(), mHandsWithJoker[Index(HandKind::TRIPS)]);
            BuildQuadsWithJoker(mask, jokers.Count(), mHandsWithJoker[Index(HandKind::QUADS)]);
            BuildStraightFlushWithJoker(mask, jokers.Count(), mHandsWithJoker[Index(HandKind::STRAIGHT_FLUSH)]);
        }

        mIsBuilt = true;
    }

    std::vector<Hand> const & GetHands(HandKind kind) const
    {
        ASSERT(mIsBuilt, "hands not built");
        ASSERT(kind != HandKind::HIGH_CARD && kind != HandKind::TWO_PAIR, "{} is never built", ToString(kind));
        return mHands[Index(kind)];
    }

    std::vector<Hand> const & GetHandsWithJoker(HandKind kind) const
    {
        ASSERT(mIsBuilt, "hands not built");
        ASSERT(kind == HandKind::TRIPS || kind == HandKind::QUADS || kind == HandKind::STRAIGHT_FLUSH, "{} is never built with jokers", ToString(kind));
        return mHandsWithJoker[Index(kind)];
    }

private:
    static constexpr CardMask FULL_DECK{(1UL << 52) - 1};

    static size_t Index(HandKind kind)
    {
        return std::to_underlying(kind);
    }

    static void BuildKRanks(CardMask mask, uint32_t k, HandKind kind, std::vector<Hand> & out)
    {
        for (auto const r : ALL_RANKS)
        {
            CardMask const rankMask = mask.RankMask(r);
            for (CardMask const comboMask : rankMask.Combinations(k))
            {
                out.emplace_back(comboMask, kind);
            }
        }
    }

    static void BuildStraight(CardMask mask, std::vector<Hand> & out)
    {
        auto const windows = std::views::concat(std::array{Rank::ACE}, ALL_RANKS)
            | std::views::transform([mask](Rank r) { return mask.RankMask(r); })
            | std::views::slide(5);
        for (auto const window : windows)
        {
            if (std::ranges::none_of(window, &CardMask::Empty))
            {
                AddStraights<5>(window, CardMask{}, out);
            }
        }
    }

    template <size_t N>
    static void AddStraights(auto const & window, CardMask hand, std::vector<Hand> & out)
    {
        if constexpr (N == 0)
        {
            out.emplace_back(hand, HandKind::STRAIGHT);
        }
        else
        {
            for (CardMask const card : window[N - 1].Iter())
            {
                AddStraights<N - 1>(window, hand.Union(card), out);
            }
        }
    }

    static void BuildFlush(CardMask mask, std::vector<Hand> & out)
    {
        for (auto const s : ALL_SUITS)
        {
            CardMask const suitMask = mask.SuitMask(s);
            for (CardMask const comboMask : suitMask.Combinations(5))
            {
                out.emplace_back(comboMask, HandKind::FLUSH);
            }
        }
    }

    static void BuildFullHouse(std::span<const Hand> trips, std::span<const Hand> pairs, std::vector<Hand> & out)
    {
        for (Hand t : trips)
        {
            for (Hand p : pairs)
            {
                if (!t.mCardMask.Overlaps(p.mCardMask))
                {
                    out.emplace_back(t.mCardMask.Union(p.mCardMask), HandKind::FULL_HOUSE);
                }
            }
        }
    }

    static void BuildStraightFlush(CardMask mask, std::vector<Hand> & out)
    {
        for (auto const s : ALL_SUITS)
        {
            auto const windows = std::views::concat(std::array{Rank::ACE}, ALL_RANKS)
                | std::views::transform([suitMask = mask.SuitMask(s)](Rank r) { return suitMask.RankMask(r); })
                | std::views::slide(5);
            for (auto const window : windows)
            {
                if (std::ranges::none_of(window, &CardMask::Empty))
                {
                    out.emplace_back(std::ranges::fold_left(window, CardMask{}, &CardMask::Union), HandKind::STRAIGHT_FLUSH);
                }
            }
        }
    }

    static bool IsCompletedByJokers(CardMask hand, CardMask mask, uint32_t numJokers)
    {
        size_t const numMissing = hand.Subtract(mask).Count();
        return numMissing > 0 && numMissing <= numJokers;
    }

    static void BuildTripsWithJoker(CardMask mask, uint32_t numJokers, std::vector<Hand> & out)
    {
        for (auto const r : ALL_RANKS)
        {
            CardMask const missing = FULL_DECK.RankMask(r).Subtract(mask);
            if (missing.Count() < numJokers)
            {
                continue;
            }
            CardMask const standIns = *missing.Combinations(numJokers).begin();
            for (CardMask const comboMask : mask.RankMask(r).Combinations(3 - numJokers))
            {
                out.emplace_back(comboMask.Union(standIns), HandKind::TRIPS);
            }
        }
    }

    static void BuildQuadsWithJoker(CardMask mask, uint32_t numJokers, std::vector<Hand> & out)
    {
        for (auto const r : ALL_RANKS)
        {
            CardMask const quads = FULL_DECK.RankMask(r);
            if (IsCompletedByJokers(quads, mask, numJokers))
            {
                out.emplace_back(quads, HandKind::QUADS);
            }
        }
    }

    static void BuildStraightFlushWithJoker(CardMask mask, uint32_t numJokers, std::vector<Hand> & out)
    {
        for (auto const s : ALL_SUITS)
        {
            auto const windows = std::views::concat(std::array{Rank::ACE}, ALL_RANKS)
                | std::views::transform([fullSuit = FULL_DECK.SuitMask(s)](Rank r) { return fullSuit.RankMask(r); })
                | std::views::slide(5);
            for (auto const window : windows)
            {
                CardMask const straightFlush = std::ranges::fold_left(window, CardMask{}, &CardMask::Union);
                if (IsCompletedByJokers(straightFlush, mask, numJokers))
                {
                    out.emplace_back(straightFlush, HandKind::STRAIGHT_FLUSH);
                }
            }
        }
    }

private:
    std::array<std::vector<Hand>, NUM_HAND_KINDS> mHands;
    std::array<std::vector<Hand>, NUM_HAND_KINDS> mHandsWithJoker;
    bool mIsBuilt;
};
}
