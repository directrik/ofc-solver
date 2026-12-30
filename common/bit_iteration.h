#pragma once

#include <bit>
#include <cstddef>
#include <cstdint>
#include <iterator>

namespace OFC::Common
{
template <typename Iterator>
struct BitView
{
    Iterator mBegin;

    explicit BitView(Iterator begin) : mBegin{begin}
    {
    }

    Iterator begin() const
    {
        return mBegin;
    }

    std::default_sentinel_t end() const
    {
        return {};
    }
};

template <typename T>
class BitIterator
{
public:
    using value_type = T;
    using difference_type = std::ptrdiff_t;

    BitIterator() = default;

    explicit BitIterator(uint64_t mask) : mRemaining{mask}
    {
    }

    T operator*() const
    {
        return T{CurrentBit()};
    }

    BitIterator & operator++()
    {
        mRemaining ^= CurrentBit();
        return *this;
    }

    BitIterator operator++(int)
    {
        BitIterator const old = *this;
        ++*this;
        return old;
    }

    bool operator==(BitIterator const &) const = default;

    bool operator==(std::default_sentinel_t) const
    {
        return mRemaining == 0;
    }

private:
    uint64_t CurrentBit() const
    {
        return mRemaining & -mRemaining;
    }

    uint64_t mRemaining{0};
};

template <typename T>
class BitCombinationIterator
{
public:
    using value_type = T;
    using difference_type = std::ptrdiff_t;

    BitCombinationIterator() = default;

    explicit BitCombinationIterator(uint64_t mask, uint32_t k) : mMask{mask}
    {
        if (k <= static_cast<uint32_t>(std::popcount(mask)))
        {
            mCurrent = LowestBits(k);
        }
    }

    T operator*() const
    {
        return T{mCurrent};
    }

    BitCombinationIterator & operator++()
    {
        uint64_t const lowest = mCurrent & -mCurrent;
        uint64_t next = ((mCurrent | ~mMask) + lowest) & mMask;
        if (next != 0)
        {
            next |= LowestBits(std::popcount(mCurrent) - std::popcount(next));
        }
        mCurrent = next;
        return *this;
    }

    BitCombinationIterator operator++(int)
    {
        BitCombinationIterator const old = *this;
        ++*this;
        return old;
    }

    bool operator==(BitCombinationIterator const &) const = default;

    bool operator==(std::default_sentinel_t) const
    {
        return mCurrent == 0;
    }

private:
    uint64_t LowestBits(uint32_t count) const
    {
        uint64_t rest = mMask;
        for (uint32_t i = 0; i < count; ++i)
        {
            rest &= rest - 1;
        }
        return mMask ^ rest;
    }

    uint64_t mMask{0};
    uint64_t mCurrent{0};
};

static_assert(std::forward_iterator<BitIterator<uint64_t>>);
static_assert(std::forward_iterator<BitCombinationIterator<uint64_t>>);
}
