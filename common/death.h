#pragma once

#include <cstdio>
#include <cstdlib>
#include <format>
#include <print>
#include <string>
#include <utility>

namespace OFC::Common
{
[[noreturn]] inline void DieImpl(char const * file, int line, char const * func, char const * cond, std::string const & msg)
{
    if (cond)
    {
        std::println(stderr, "{}:{}: {}: assertion `{}` failed: {}", file, line, func, cond, msg);
    }
    else
    {
        std::println(stderr, "{}:{}: {}: died: {}", file, line, func, msg);
    }
    std::abort();
}
}

#define DIE(...) \
    ::OFC::Common::DieImpl(__FILE__, __LINE__, __func__, nullptr, std::string{__VA_OPT__(std::format(__VA_ARGS__))})

#define DIE_ENUM(e) DIE("unexpected enum value: {}", std::to_underlying(e))

#define ASSERT(cond, ...)                                                    \
    do {                                                                     \
        if (!(cond)) [[unlikely]] {                                          \
            ::OFC::Common::DieImpl(__FILE__, __LINE__, __func__, #cond,      \
                    std::string{__VA_OPT__(std::format(__VA_ARGS__))});      \
        }                                                                    \
    } while (0)
