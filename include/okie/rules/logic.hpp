#pragma once
#include <optional>
#include <string_view>
#include <utility>

namespace okie {
    template<typename Rule>
    struct RuleHolder {
        [[no_unique_address]] Rule rule;
    };

    template<typename... Rules>
    struct AndRule : RuleHolder<Rules>... {
        constexpr std::optional<std::string_view> operator()(const auto &v) const {
            std::optional<std::string_view> result;

            auto check = [&]<typename R>(const RuleHolder<R> &holder) {
                if (!result.has_value()) result = holder.rule(v);
                return result.has_value();
            };

            (check(static_cast<const RuleHolder<Rules> &>(*this)) || ...);
            return result;
        }
    };

    template<typename... Rules>
    struct OrRule : RuleHolder<Rules>... {
        constexpr std::optional<std::string_view> operator()(const auto &v) const {
            std::optional<std::string_view> last_err;

            auto check = [&]<typename R>(const RuleHolder<R> &holder) {
                last_err = holder.rule(v);
                return !last_err.has_value();
            };

            if ((check(static_cast<const RuleHolder<Rules> &>(*this)) || ...)) {
                return std::nullopt;
            }
            return last_err;
        }
    };

    template<typename... Rules>
    constexpr auto And(Rules... r) {
        return AndRule<Rules...>{{std::move(r)}...};
    }

    template<typename... Rules>
    constexpr auto Or(Rules... r) {
        return OrRule<Rules...>{{std::move(r)}...};
    }
}
