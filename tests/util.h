#pragma once

#include <array>

#include "game/types.h"
#include "game/card.h"
#include "game/hand_builder.h"

namespace OFC::Tests
{
using namespace Game;

template <typename T>
inline bool VectorsPermute(std::vector<T> const & v1, std::vector<T> const & v2)
{
    return std::is_permutation(v1.begin(), v1.end(), v2.begin(), v2.end());
}

template <typename T>
inline bool NestedVectorsPermute(std::vector<std::vector<T>> const & v1, std::vector<std::vector<T>> const & v2)
{
    return std::is_permutation(v1.begin(), v1.end(), v2.begin(), v2.end(), &VectorsPermute<T>);
}

static constexpr Card CARD_2C{Rank::TWO, Suit::CLUB};
static constexpr Card CARD_2D{Rank::TWO, Suit::DIAMOND};
static constexpr Card CARD_2H{Rank::TWO, Suit::HEART};
static constexpr Card CARD_2S{Rank::TWO, Suit::SPADE};

static constexpr Card CARD_3C{Rank::THREE, Suit::CLUB};
static constexpr Card CARD_3D{Rank::THREE, Suit::DIAMOND};
static constexpr Card CARD_3H{Rank::THREE, Suit::HEART};
static constexpr Card CARD_3S{Rank::THREE, Suit::SPADE};

static constexpr Card CARD_4C{Rank::FOUR, Suit::CLUB};
static constexpr Card CARD_4D{Rank::FOUR, Suit::DIAMOND};
static constexpr Card CARD_4H{Rank::FOUR, Suit::HEART};
static constexpr Card CARD_4S{Rank::FOUR, Suit::SPADE};

static constexpr Card CARD_5C{Rank::FIVE, Suit::CLUB};
static constexpr Card CARD_5D{Rank::FIVE, Suit::DIAMOND};
static constexpr Card CARD_5H{Rank::FIVE, Suit::HEART};
static constexpr Card CARD_5S{Rank::FIVE, Suit::SPADE};

static constexpr Card CARD_6C{Rank::SIX, Suit::CLUB};
static constexpr Card CARD_6D{Rank::SIX, Suit::DIAMOND};
static constexpr Card CARD_6H{Rank::SIX, Suit::HEART};
static constexpr Card CARD_6S{Rank::SIX, Suit::SPADE};

static constexpr Card CARD_7C{Rank::SEVEN, Suit::CLUB};
static constexpr Card CARD_7D{Rank::SEVEN, Suit::DIAMOND};
static constexpr Card CARD_7H{Rank::SEVEN, Suit::HEART};
static constexpr Card CARD_7S{Rank::SEVEN, Suit::SPADE};

static constexpr Card CARD_8C{Rank::EIGHT, Suit::CLUB};
static constexpr Card CARD_8D{Rank::EIGHT, Suit::DIAMOND};
static constexpr Card CARD_8H{Rank::EIGHT, Suit::HEART};
static constexpr Card CARD_8S{Rank::EIGHT, Suit::SPADE};

static constexpr Card CARD_9C{Rank::NINE, Suit::CLUB};
static constexpr Card CARD_9D{Rank::NINE, Suit::DIAMOND};
static constexpr Card CARD_9H{Rank::NINE, Suit::HEART};
static constexpr Card CARD_9S{Rank::NINE, Suit::SPADE};

static constexpr Card CARD_TC{Rank::TEN, Suit::CLUB};
static constexpr Card CARD_TD{Rank::TEN, Suit::DIAMOND};
static constexpr Card CARD_TH{Rank::TEN, Suit::HEART};
static constexpr Card CARD_TS{Rank::TEN, Suit::SPADE};

static constexpr Card CARD_JC{Rank::JACK, Suit::CLUB};
static constexpr Card CARD_JD{Rank::JACK, Suit::DIAMOND};
static constexpr Card CARD_JH{Rank::JACK, Suit::HEART};
static constexpr Card CARD_JS{Rank::JACK, Suit::SPADE};

static constexpr Card CARD_QC{Rank::QUEEN, Suit::CLUB};
static constexpr Card CARD_QD{Rank::QUEEN, Suit::DIAMOND};
static constexpr Card CARD_QH{Rank::QUEEN, Suit::HEART};
static constexpr Card CARD_QS{Rank::QUEEN, Suit::SPADE};

static constexpr Card CARD_KC{Rank::KING, Suit::CLUB};
static constexpr Card CARD_KD{Rank::KING, Suit::DIAMOND};
static constexpr Card CARD_KH{Rank::KING, Suit::HEART};
static constexpr Card CARD_KS{Rank::KING, Suit::SPADE};

static constexpr Card CARD_AC{Rank::ACE, Suit::CLUB};
static constexpr Card CARD_AD{Rank::ACE, Suit::DIAMOND};
static constexpr Card CARD_AH{Rank::ACE, Suit::HEART};
static constexpr Card CARD_AS{Rank::ACE, Suit::SPADE};

static constexpr auto ALL_CARDS = std::array{
    CARD_2C, CARD_2D, CARD_2H, CARD_2S,
    CARD_3C, CARD_3D, CARD_3H, CARD_3S,
    CARD_4C, CARD_4D, CARD_4H, CARD_4S,
    CARD_5C, CARD_5D, CARD_5H, CARD_5S,
    CARD_6C, CARD_6D, CARD_6H, CARD_6S,
    CARD_7C, CARD_7D, CARD_7H, CARD_7S,
    CARD_8C, CARD_8D, CARD_8H, CARD_8S,
    CARD_9C, CARD_9D, CARD_9H, CARD_9S,
    CARD_TC, CARD_TD, CARD_TH, CARD_TS,
    CARD_JC, CARD_JD, CARD_JH, CARD_JS,
    CARD_QC, CARD_QD, CARD_QH, CARD_QS,
    CARD_KC, CARD_KD, CARD_KH, CARD_KS,
    CARD_AC, CARD_AD, CARD_AH, CARD_AS,
};
}
