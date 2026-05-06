#pragma once
#include <vector>
#include <iostream>

namespace okie {
    template<typename T, typename... Rules>
    class Validated {
        T value;
        [[no_unique_address]] std::tuple<Rules...> rules;

    public:
        explicit constexpr Validated(T val, Rules... r)
            : value(std::move(val)), rules(std::move(r)...) {
        }

        explicit constexpr Validated(T val)
            : value(std::move(val)), rules(Rules{}...) {
        }


        [[nodiscard]] bool is_ok() const noexcept {
            return std::apply([this](auto &&... r) {
                return ( !r(value).has_value() && ... );
            }, rules);
        }

        [[nodiscard]] std::vector<std::string> errs() const {
            std::vector<std::string> errors;
            std::apply([this, &errors](auto &&... r) {
                ([&](auto &&rule) {
                    if (auto err = rule(value)) {
                        errors.push_back(std::string(*err));
                    }
                }(r), ...);
            }, rules);
            return errors;
        }

        const T &operator*() const noexcept { return value; }
        const T *operator->() const noexcept { return &value; }
        explicit operator const T &() const noexcept { return value; }
    };

    template<typename T, auto... RuleFuncs>
    using Valid = Validated<T, decltype(RuleFuncs)...>;

    inline std::ostream &operator<<(std::ostream &os, const std::vector<std::string> &errs) {
        os << "[";
        for (size_t i = 0; i < errs.size(); ++i) {
            os << "\"" << errs[i] << "\"";
            if (i < errs.size() - 1) os << ", ";
        }
        os << "]";
        return os;
    }


    template<typename T>
    std::ostream &operator<<(std::ostream &os, const Validated<T> &v) {
        if (v.is_ok()) {
            os << *v;
        } else {
            os << "InvalidData" << v.errs();
        }
        return os;
    }
}
