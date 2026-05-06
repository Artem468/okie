#include <okie/okie.hpp>
#include <iostream>
#include <string>

using namespace okie;

struct User {
    Valid<std::string, Or(is_email(), min_len<10>(), max_len<20>())> email;
    Valid<std::string, And(max_len<20>(), min_len<10>())> password;
    Valid<int, range<18, 99>()> age;
    Valid<std::string, is_uuid()> id;

    User(const std::string &e, const std::string &p, const int a, std::string i)
        : email(e),
          password(p),
          age(a),
          id(std::move(i)) {
    }

    [[nodiscard]] bool is_valid() const {
        return email.is_ok() && password.is_ok() && age.is_ok() && id.is_ok();
    }

    void print_errors() const {
        if (!email.is_ok()) std::cout << "Email err: " << email.errs() << "\n";
        if (!password.is_ok()) std::cout << "Password err: " << password.errs() << "\n";
        if (!age.is_ok()) std::cout << "Age err: " << age.errs() << "\n";
        if (!id.is_ok()) std::cout << "ID err: " << id.errs() << "\n";
    }
};

int main() {
    std::cout << "--- Testing Zero-Cost Validated Structure (Final) ---\n";
    std::cout << "Size of User struct: " << sizeof(User) << " bytes\n\n";

    if (const User bad_user("not-an-email", "123", 15, "bad-uuid"); !bad_user.is_valid()) {
        std::cout << "[X] User is invalid as expected:\n";
        bad_user.print_errors();
    }

    std::cout << "\n-----------------------------------\n";

    if (const User good_user("admin@okie.dev", "ksjdhfbjksdhfb6565165165165165", 25,
                             "550e8400-e29b-41d4-a716-446655440000"); good_user.is_valid()) {
        std::cout << "[V] User is All Right!\n";
        std::cout << "Email: " << *good_user.email << "\n";
        std::cout << "Password: " << *good_user.password << "\n";
        std::cout << "Age: " << *good_user.age << "\n";
        std::cout << "ID: " << *good_user.id << "\n";
    } else {
        std::cout << "[V] User is Wrong!\n";
        good_user.print_errors();
    }

    return 0;
}
