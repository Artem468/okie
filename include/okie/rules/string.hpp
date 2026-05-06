#pragma once
#include <string_view>
#include <optional>
#include <regex>

namespace okie {
    inline size_t utf8_len(const std::string_view s) {
        size_t len = 0;
        for (const char i: s) {
            if ((static_cast<unsigned char>(i) & 0xC0) != 0x80) len++;
        }
        return len;
    }

    template<size_t N>
    struct MinBytes {
        constexpr std::optional<std::string_view> operator()(std::string_view s) const {
            if (s.length() < N) return "Too few bytes";
            return std::nullopt;
        }
    };

    template<size_t N>
    constexpr auto min_bytes() { return MinBytes<N>{}; }

    template<size_t N>
    struct MaxBytes {
        constexpr std::optional<std::string_view> operator()(std::string_view s) const {
            if (s.length() > N) return "Too many bytes";
            return std::nullopt;
        }
    };

    template<size_t N>
    constexpr auto max_bytes() { return MaxBytes<N>{}; }

    template<size_t N>
    struct MinLen {
        constexpr std::optional<std::string_view> operator()(std::string_view s) const {
            if (utf8_len(s) < N) return "Value too short";
            return std::nullopt;
        }
    };

    template<size_t N>
    constexpr auto min_len() { return MinLen<N>{}; }

    template<size_t N>
    struct MaxLen {
        constexpr std::optional<std::string_view> operator()(std::string_view s) const {
            if (utf8_len(s) > N) return "Value too long";
            return std::nullopt;
        }
    };

    template<size_t N>
    constexpr auto max_len() { return MaxLen<N>{}; }

    struct IsEmail {
        std::optional<std::string_view> operator()(const std::string_view s) const {
            if (s.find('@') == std::string_view::npos) return "Invalid email";
            return std::nullopt;
        }
    };

    constexpr auto is_email() { return IsEmail{}; }

    struct IsNumeric {
        constexpr std::optional<std::string_view> operator()(std::string_view s) const {
            if (s.empty()) return "Empty";
            for (char c: s) if (!std::isdigit(static_cast<unsigned char>(c))) return "Not numeric";
            return std::nullopt;
        }
    };

    constexpr auto is_numeric() { return IsNumeric{}; }

    struct IsAlphanumeric {
        constexpr std::optional<std::string_view> operator()(std::string_view s) const {
            if (s.empty()) return "Value is empty";
            for (const char c: s) {
                if (!std::isalnum(static_cast<unsigned char>(c))) return "Must be alphanumeric";
            }
            return std::nullopt;
        }
    };

    constexpr auto is_alphanumeric() { return IsAlphanumeric{}; }

    struct IsUuid {
        std::optional<std::string_view> operator()(const std::string_view s) const {
            static const std::regex uuid_regex(
                R"(^[0-9a-fA-F]{8}-[0-9a-fA-F]{4}-[0-9a-fA-F]{4}-[0-9a-fA-F]{4}-[0-9a-fA-F]{12}$)"
            );
            if (!std::regex_match(s.begin(), s.end(), uuid_regex)) return "Invalid UUID format";
            return std::nullopt;
        }
    };

    constexpr auto is_uuid() { return IsUuid{}; }
}
