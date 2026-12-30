#pragma once

#include <optional>
#include <span>
#include <vector>

#include "game/types.h"
#include "game/hand_builder.h"

namespace OFC::Game
{
class FantasySolver
{
public:
    [[nodiscard]] std::optional<std::span<Hand const>> Solve(CardMask cards)
    {
        mSolution.clear();
        mBuilder.Build(cards);

        auto const quadsOrBetter = std::views::concat(
            mBuilder.GetHands(HandKind::STRAIGHT_FLUSH),
            mBuilder.GetHands(HandKind::QUADS),
            mBuilder.GetHandsWithJoker(HandKind::STRAIGHT_FLUSH),
            mBuilder.GetHandsWithJoker(HandKind::QUADS)
        );
        if (!quadsOrBetter.empty())
        {
            mSolution.push_back(quadsOrBetter.front());
            return mSolution;
        }

        auto const trips = std::views::concat(mBuilder.GetHands(HandKind::TRIPS), mBuilder.GetHandsWithJoker(HandKind::TRIPS));
        auto const tripsOrBetter = std::views::concat(mBuilder.GetHands(HandKind::TRIPS), mBuilder.GetHands(HandKind::STRAIGHT), mBuilder.GetHands(HandKind::FLUSH), mBuilder.GetHands(HandKind::FULL_HOUSE));

        for (Hand top : trips)
        {
            for (Hand middle : tripsOrBetter)
            {
                for (Hand bottom : tripsOrBetter)
                {
                    if (middle.mCardMask.Overlaps(bottom.mCardMask))
                    {
                        continue;
                    }
                    if (top.mCardMask.Overlaps(middle.mCardMask))
                    {
                        continue;
                    }
                    if (top.mCardMask.Overlaps(bottom.mCardMask))
                    {
                        continue;
                    }
                    if (bottom.BeatsOrTies(middle) && middle.BeatsOrTies(top))
                    {
                        mSolution.assign({top, middle, bottom});
                        return mSolution;
                    }
                }
            }
        }

        return std::nullopt;
    }

private:
    HandBuilder mBuilder;
    std::vector<Hand> mSolution;
};
}
