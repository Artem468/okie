#pragma once
#include <tuple>
#include <optional>
#include <string_view>

namespace okie {
    template<typename... Rules>
    struct And {
        [[no_unique_address]] std::tuple<Rules...> rules;

        constexpr explicit And(Rules... r) : rules(std::move(r)...) {}

        template<typename T>
        auto operator()(const T& v) const -> std::optional<std::string_view> {
            return std::apply([&v](auto&&... r) -> std::optional<std::string_view> {
                std::optional<std::string_view> result;
                ((result = r(v), result.has_value()) || ...);
                return result;
            }, rules);
        }
    };

    template<typename... Rules>
    struct Or {
        [[no_unique_address]] std::tuple<Rules...> rules;

        constexpr explicit Or(Rules... r) : rules(std::move(r)...) {}

        template<typename T>
        auto operator()(const T& v) const -> std::optional<std::string_view> {
            return std::apply([&v](auto&&... r) -> std::optional<std::string_view> {
                std::optional<std::string_view> last_err;

                if (((!(last_err = r(v)).has_value()) || ...)) return std::nullopt;
                return last_err;
            }, rules);
        }
    };

}
