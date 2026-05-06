#pragma once
#include <string_view>
#include <optional>
#include <regex>

namespace okie {
    struct IsUrl {
        std::optional<std::string_view> operator()(const std::string_view s) const {
            static const std::regex url_pattern(
                R"(^https?://[^\s/$.?#].[^\s]*$)"
            );

            if (!std::regex_match(s.begin(), s.end(), url_pattern)) {
                return "Invalid URL format";
            }
            return std::nullopt;
        }
    };

    constexpr auto is_url() { return IsUrl{}; }
}
