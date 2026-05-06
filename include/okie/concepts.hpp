#pragma once
#include <concepts>
#include <optional>
#include <string>

namespace okie {
    template<typename F, typename T>
    concept Rule = requires(F f, T v) {
        { f(v) } -> std::same_as<std::optional<std::string>>;
    };
}