#pragma once
#include "../concepts.hpp"

namespace okie {
    template<auto Min, auto Max>
    struct Range {
        template<typename T>
        constexpr std::optional<std::string_view> operator()(const T &val) const {
            if (val < Min || val > Max) return "Value out of range";
            return std::nullopt;
        }
    };

    template<auto Min, auto Max>
    constexpr auto range() { return Range<Min, Max>{}; }
}
