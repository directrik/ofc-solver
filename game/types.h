#pragma once

#include <cstdint>
#include <generator>
#include <initializer_list>
#include <string_view>

#include "common/death.h"

namespace OFC::Game
{
enum class Rank: uint8_t
{
    TWO,
    THREE,
    FOUR,
    FIVE,
    SIX,
    SEVEN,
    EIGHT,
    NINE,
    TEN,
    JACK,
    QUEEN,
    KING,
    ACE,
};

constexpr inline std::string_view ToString(Rank r)
{
    switch (r)
    {
    case Rank::TWO:
        return "2";
    case Rank::THREE:
        return "3";
    case Rank::FOUR:
        return "4";
    case Rank::FIVE:
        return "5";
    case Rank::SIX:
        return "6";
    case Rank::SEVEN:
        return "7";
    case Rank::EIGHT:
        return "8";
    case Rank::NINE:
        return "9";
    case Rank::TEN:
        return "T";
    case Rank::JACK:
        return "J";
    case Rank::QUEEN:
        return "Q";
    case Rank::KING:
        return "K";
    case Rank::ACE:
        return "A";
    }
    DIE_ENUM(r);
}

static constexpr auto ALL_RANKS = {Rank::TWO, Rank::THREE, Rank::FOUR, Rank::FIVE, Rank::SIX, Rank::SEVEN, Rank::EIGHT, Rank::NINE, Rank::TEN, Rank::JACK, Rank::QUEEN, Rank::KING, Rank::ACE};
static constexpr uint8_t NUM_RANKS = static_cast<uint8_t>(ALL_RANKS.size());


enum class Suit: uint8_t
{
    CLUB,
    DIAMOND,
    HEART,
    SPADE,
};

static constexpr auto ALL_SUITS = {Suit::CLUB, Suit::DIAMOND, Suit::HEART, Suit::SPADE};
static constexpr uint8_t NUM_SUITS = static_cast<uint8_t>(ALL_SUITS.size());

constexpr inline std::string_view ToString(Suit s)
{
    switch (s)
    {
    case Suit::CLUB:
        return "C";
    case Suit::DIAMOND:
        return "D";
    case Suit::HEART:
        return "H";
    case Suit::SPADE:
        return "S";
    }
    DIE_ENUM(s);
}


enum class HandKind: uint8_t
{
    HIGH_CARD,
    PAIR,
    TWO_PAIR,
    TRIPS,
    STRAIGHT,
    FLUSH,
    FULL_HOUSE,
    QUADS,
    STRAIGHT_FLUSH,
};

static constexpr auto ALL_HAND_KINDS = {HandKind::HIGH_CARD, HandKind::PAIR, HandKind::TWO_PAIR, HandKind::TRIPS, HandKind::STRAIGHT, HandKind::FLUSH, HandKind::FULL_HOUSE, HandKind::QUADS, HandKind::STRAIGHT_FLUSH};
static constexpr auto NUM_HAND_KINDS = ALL_HAND_KINDS.size();

constexpr inline std::string_view ToString(HandKind k)
{
    switch (k)
    {
    case HandKind::HIGH_CARD:
        return "HIGH_CARD";
    case HandKind::PAIR:
        return "PAIR";
    case HandKind::TWO_PAIR:
        return "TWO_PAIR";
    case HandKind::TRIPS:
        return "TRIPS";
    case HandKind::STRAIGHT:
        return "STRAIGHT";
    case HandKind::FLUSH:
        return "FLUSH";
    case HandKind::FULL_HOUSE:
        return "FULL_HOUSE";
    case HandKind::QUADS:
        return "QUADS";
    case HandKind::STRAIGHT_FLUSH:
        return "STRAIGHT_FLUSH";
    }
    DIE_ENUM(k);
}
}
