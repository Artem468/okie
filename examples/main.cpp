#include <okie/okie.hpp>
#include <iostream>
#include <string>

using namespace okie;

struct User {
    Valid<std::string, is_email()> email;
    Valid<int,         range<18, 99>()> age;
    Valid<std::string, is_uuid()> id;

    User(std::string e, const int a, std::string i)
        : email(std::move(e)),
          age(a),
          id(std::move(i))
    {}

    [[nodiscard]] bool is_valid() const {
        return email.is_ok() && age.is_ok() && id.is_ok();
    }

    void print_errors() const {
        if (!email.is_ok()) std::cout << "Email err: " << email.errs() << "\n";
        if (!age.is_ok())   std::cout << "Age err: " << age.errs() << "\n";
        if (!id.is_ok())    std::cout << "ID err: " << id.errs() << "\n";
    }
};

int main() {
    std::cout << "--- Testing Zero-Cost Validated Structure (Final) ---\n";
    std::cout << "Size of User struct: " << sizeof(User) << " bytes\n\n";

    if (const User bad_user("not-an-email", 15, "bad-uuid"); !bad_user.is_valid()) {
        std::cout << "[X] User is invalid as expected:\n";
        bad_user.print_errors();
    }

    std::cout << "\n-----------------------------------\n";

    if (const User good_user("admin@okie.dev", 25, "550e8400-e29b-41d4-a716-446655440000"); good_user.is_valid()) {
        std::cout << "[V] User is All Right!\n";
        std::cout << "Email: " << *good_user.email << "\n";
        std::cout << "Age: " << *good_user.age << "\n";
        std::cout << "ID: " << *good_user.id << "\n";
    }

    return 0;
}
