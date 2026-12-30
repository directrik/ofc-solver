#pragma once

#include <chrono>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <print>
#include <random>
#include <string>

#include "game/card_mask.h"
#include "game/fantasy_solver.h"
#include "simulation/deck_sampler.h"

namespace OFC::Simulation
{
class FantasySimulator
{
public:
    FantasySimulator(uint32_t deckSampleSize, uint32_t numJokers, std::mt19937_64 & rng) : mSampler{deckSampleSize, numJokers, rng}
    {
    }

    uint32_t Run(uint32_t numIters) const
    {
        uint32_t numSolvable = 0;
        uint32_t batchIters = 0;
        Game::FantasySolver solver;
        auto batchStart = std::chrono::steady_clock::now();
        for (uint32_t i = 1; i <= numIters; ++i)
        {
            Game::CardMask deck = mSampler.Sample();
            numSolvable += solver.Solve(deck).has_value();
            ++batchIters;

            if (batchIters == BATCH_SIZE || i == numIters)
            {
                auto const now = std::chrono::steady_clock::now();
                std::chrono::duration<double, std::micro> const elapsed = now - batchStart;
                std::print("\r{}/{} {:10.1f} us/iter", i, numIters, elapsed.count() / batchIters);
                std::fflush(stdout);

                batchIters = 0;
                batchStart = now;
            }
        }
        return numSolvable;
    }

    void RunInteractive() const
    {
        Game::FantasySolver solver;
        std::string line;
        do
        {
            Game::CardMask deck = mSampler.Sample();

            std::println();
            PrintGrid(deck);
            std::print("[enter] reveal: ");
            std::fflush(stdout);
            std::getline(std::cin, line);

            if (auto const solution = solver.Solve(deck))
            {
                for (Game::Hand const & hand : *solution)
                {
                    PrintHand(hand, deck);
                }
            }
            else
            {
                std::println("not solvable");
            }
            std::print("[enter] next, [q] quit: ");
            std::fflush(stdout);
        }
        while (std::getline(std::cin, line) && line != "q");
    }

private:
    static void PrintGrid(Game::CardMask cards)
    {
        for (auto const r : Game::ALL_RANKS)
        {
            Game::CardMask const rankMask = cards.RankMask(r);
            if (rankMask.Empty())
            {
                continue;
            }
            for (auto const s : Game::ALL_SUITS)
            {
                Game::CardMask const card = rankMask.SuitMask(s);
                std::print("{} ", card.Empty() ? "  " : card.ToCard().ToString());
            }
            std::println();
        }
        std::println("jokers: {}", cards.JokerMask().Count());
    }

    static void PrintHand(Game::Hand const & hand, Game::CardMask dealt)
    {
        std::print("{:<15}", Game::ToString(hand.mKind));
        for (Game::Card const card : hand.mCardMask.ToCards())
        {
            bool const isJoker = !dealt.Overlaps(Game::CardMask::FromCard(card));
            std::print("{}{} ", card.ToString(), isJoker ? "*" : "");
        }
        std::println();
    }

private:
    static constexpr auto BATCH_SIZE = 1000;

    DeckSampler mSampler;
};
}
