#include <charconv>
#include <cstdint>
#include <cstdio>
#include <optional>
#include <print>
#include <random>
#include <string_view>

#include "simulation/fantasy_simulator.h"

namespace OFC::Simulation
{
static std::optional<uint32_t> ParseUint32(std::string_view arg)
{
    uint32_t out = 0;
    char const * const end = arg.data() + arg.size();
    auto const [ptr, ec] = std::from_chars(arg.data(), end, out);
    if (ec != std::errc{} || ptr != end)
    {
        return std::nullopt;
    }
    return out;
}
}

int main(int argc, char ** argv)
{
    bool const interactive = argc == 3;
    std::optional<uint32_t> const parsedSize = argc >= 3 ? OFC::Simulation::ParseUint32(argv[1]) : std::nullopt;
    std::optional<uint32_t> const parsedJokers = argc >= 3 ? OFC::Simulation::ParseUint32(argv[2]) : std::nullopt;
    std::optional<uint32_t> const parsedIters = argc == 4 ? OFC::Simulation::ParseUint32(argv[3]) : std::nullopt;
    if (!parsedSize || !parsedJokers || (!parsedIters && !interactive))
    {
        std::println(stderr, "usage: {} <deckSampleSize> <numJokers> [numIters]", argv[0]);
        return 1;
    }
    uint32_t const deckSampleSize = *parsedSize;
    uint32_t const numJokers = *parsedJokers;

    if (!(deckSampleSize >= 14 && deckSampleSize <= 17))
    {
        std::println(stderr, "<deckSampleSize> must be between 14 and 17");
        return 1;
    }
    if (numJokers > 2)
    {
        std::println(stderr, "<numJokers> must be between 0 and 2");
        return 1;
    }

    uint64_t const seed = std::random_device{}();
    std::println("seed={}", seed);
    std::mt19937_64 rng{seed};

    OFC::Simulation::FantasySimulator simulator{deckSampleSize, numJokers, rng};
    if (interactive)
    {
        simulator.RunInteractive();
        return 0;
    }

    uint32_t const numIters = *parsedIters;
    uint32_t const numSolvable = simulator.Run(numIters);

    std::println("\nsolvable: {:g}%", 100.0 * numSolvable / numIters);
}
