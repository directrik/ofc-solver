# OFC Fantasy Land Solver

Solves Fantasy Land for Open Face Chinese Poker, with support for up to 2 Jokers.

## Dependencies

Requires CMake, Ninja and GCC 16.

## Setup

```sh
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_COMPILER=g++-16
```

## Tests

```sh
ninja -C build tests
```

## Simulation

```sh
ninja -C build fantasy
./bin/fantasy <deckSampleSize> <numJokers> [numIters]
```

`deckSampleSize` is 14 to 17 and `numJokers` is 0 to 2. Leave out `numIters` for interactive mode.

## Results

Percentage of random deals that are solvable, over 10 million deals each:

| Cards dealt | 0 jokers | 2 jokers |
|---|---|---|
| 14 | 10.49% | 37.73% |
| 15 | 19.51% | 49.71% |
| 16 | 34.73% | 63.87% |
| 17 | 54.78% | 77.75% |

For example, for 17 cards and 2 jokers:

```sh
./bin/fantasy 17 2 10000000
```
